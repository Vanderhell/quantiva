#include "quantiva/kalman2_cov_update_q.h"

#include <limits.h>
#include <stddef.h>
#include "internal/q_arithmetic_support.h"

static bool covariance_is_psd(const quantiva_kalman2_cov_q *p)
{
    if (p->p00_q16_16 < 0 || p->p11_q16_16 < 0) return false;
    return (int64_t)p->p00_q16_16 * p->p11_q16_16 >=
           (int64_t)p->p01_q16_16 * p->p01_q16_16;
}

static bool qmul(int32_t a, int32_t b, int32_t *out)
{
    return quantiva_internal_q_mul_round_even(a, b, 16u, out);
}

static bool narrow_sum(int64_t value, int32_t *out)
{
    if (value < INT32_MIN || value > INT32_MAX) return false;
    *out = (int32_t)value;
    return true;
}

bool quantiva_kalman2_cov_update_q(const quantiva_kalman2_cov_q *prior,
                             int32_t gain_pos_q16_16,
                             int32_t gain_vel_q16_16,
                             int32_t measurement_variance_q16_16,
                             quantiva_kalman2_cov_q *posterior)
{
    int32_t alpha, m00, m01, kv_a, kv_b, m10, m11;
    int32_t kp_r, kv_r, noise00, noise01, noise11;
    int32_t alpha_m00, kv_m00, kv_m10;
    quantiva_kalman2_cov_q result;

    if (prior == NULL || posterior == NULL ||
        gain_pos_q16_16 < 0 || gain_pos_q16_16 > 65536 ||
        measurement_variance_q16_16 < 0 || !covariance_is_psd(prior)) {
        return false;
    }
    alpha = 65536 - gain_pos_q16_16;

    /* M P M^T, M = I - K H; round each Q multiply nearest-even. */
    if (!qmul(alpha, prior->p00_q16_16, &m00) ||
        !qmul(alpha, prior->p01_q16_16, &m01) ||
        !qmul(gain_vel_q16_16, prior->p00_q16_16, &kv_a) ||
        !narrow_sum((int64_t)prior->p01_q16_16 - kv_a, &m10) ||
        !qmul(gain_vel_q16_16, prior->p01_q16_16, &kv_b) ||
        !narrow_sum((int64_t)prior->p11_q16_16 - kv_b, &m11)) {
        return false;
    }

    /* K R K^T; nested products define the fixed-point stage rounding. */
    if (!qmul(gain_pos_q16_16, measurement_variance_q16_16, &kp_r) ||
        !qmul(gain_vel_q16_16, measurement_variance_q16_16, &kv_r) ||
        !qmul(gain_pos_q16_16, kp_r, &noise00) ||
        !qmul(gain_pos_q16_16, kv_r, &noise01) ||
        !qmul(gain_vel_q16_16, kv_r, &noise11) ||
        !qmul(alpha, m00, &alpha_m00) ||
        !qmul(gain_vel_q16_16, m00, &kv_m00) ||
        !qmul(gain_vel_q16_16, m10, &kv_m10) ||
        !narrow_sum((int64_t)alpha_m00 + noise00, &result.p00_q16_16) ||
        !narrow_sum((int64_t)m01 - kv_m00 + noise01, &result.p01_q16_16) ||
        !narrow_sum((int64_t)m11 - kv_m10 + noise11, &result.p11_q16_16) ||
        !covariance_is_psd(&result)) {
        return false;
    }

    *posterior = result;
    return true;
}

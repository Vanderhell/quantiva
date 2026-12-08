#include <quantiva/kalman2_cov_update_q.h>

#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t state = UINT32_C(0x2848a29d);

static uint32_t next_u32(void)
{
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    return state;
}

static long double abs_ld(long double x) { return x < 0.0L ? -x : x; }

/* Real-valued Joseph update, evaluated in long double and rounded only by
 * the production API's documented Q16.16 staged arithmetic. */
static void reference_diagonal_or_correlated(
    const quantiva_kalman2_cov_q *p, int32_t kp_raw, int32_t kv_raw,
    int32_t r_raw, long double expected[3])
{
    const long double scale = 65536.0L;
    long double kp = (long double)kp_raw / scale;
    long double kv = (long double)kv_raw / scale;
    long double alpha = 1.0L - kp;
    expected[0] = alpha * alpha * p->p00_q16_16 + kp * kp * r_raw;
    expected[1] = alpha * (p->p01_q16_16 - kv * p->p00_q16_16) +
                  kp * kv * r_raw;
    expected[2] = kv * kv * p->p00_q16_16 -
                  2.0L * kv * p->p01_q16_16 + p->p11_q16_16 +
                  kv * kv * r_raw;
}

int main(void)
{
    unsigned i;
    quantiva_kalman2_cov_q prior, output, saved;

    /* Basis cases exercise identity update, full position gain, correlated
     * covariance, in-place operation and preservation on rejection. */
    prior.p00_q16_16 = 65536; prior.p01_q16_16 = 0; prior.p11_q16_16 = 131072;
    CHECK(quantiva_kalman2_cov_update_q(&prior, 0, 0, 0, &output));
    CHECK(output.p00_q16_16 == prior.p00_q16_16 &&
          output.p01_q16_16 == prior.p01_q16_16 &&
          output.p11_q16_16 == prior.p11_q16_16);
    CHECK(quantiva_kalman2_cov_update_q(&prior, 65536, 0, 0, &output));
    CHECK(output.p00_q16_16 == 0 && output.p01_q16_16 == 0);
    prior.p00_q16_16 = 262144; prior.p01_q16_16 = 32768; prior.p11_q16_16 = 131072;
    saved = prior;
    CHECK(quantiva_kalman2_cov_update_q(&prior, 32768, 0, 65536, &prior));
    CHECK(prior.p00_q16_16 != saved.p00_q16_16);

    output.p00_q16_16 = 17; output.p01_q16_16 = -19; output.p11_q16_16 = 23;
    saved = output;
    CHECK(!quantiva_kalman2_cov_update_q(0, 32768, 0, 0, &output));
    CHECK(output.p00_q16_16 == saved.p00_q16_16 && output.p01_q16_16 == saved.p01_q16_16 && output.p11_q16_16 == saved.p11_q16_16);
    CHECK(!quantiva_kalman2_cov_update_q(&prior, -1, 0, 0, &output));
    CHECK(output.p00_q16_16 == saved.p00_q16_16 && output.p01_q16_16 == saved.p01_q16_16 && output.p11_q16_16 == saved.p11_q16_16);
    CHECK(!quantiva_kalman2_cov_update_q(&prior, 65537, 0, 0, &output));
    CHECK(output.p00_q16_16 == saved.p00_q16_16 && output.p01_q16_16 == saved.p01_q16_16 && output.p11_q16_16 == saved.p11_q16_16);
    CHECK(!quantiva_kalman2_cov_update_q(&prior, 32768, 0, -1, &output));
    CHECK(output.p00_q16_16 == saved.p00_q16_16 && output.p01_q16_16 == saved.p01_q16_16 && output.p11_q16_16 == saved.p11_q16_16);
    prior.p00_q16_16 = -1;
    CHECK(!quantiva_kalman2_cov_update_q(&prior, 32768, 0, 0, &output));
    CHECK(output.p00_q16_16 == saved.p00_q16_16 && output.p01_q16_16 == saved.p01_q16_16 && output.p11_q16_16 == saved.p11_q16_16);
    CHECK(!quantiva_kalman2_cov_update_q(&saved, 32768, 0, 0, 0));

    for (i = 0u; i < 100000u; ++i) {
        int32_t kp = (int32_t)(next_u32() % 65537u);
        int32_t kv = (int32_t)(next_u32() % 131073u) - 65536;
        int32_t p00 = (int32_t)(next_u32() % 1000000u) + 65536;
        int32_t p11 = (int32_t)(next_u32() % 1000000u) + 65536;
        int32_t magnitude = (p00 < p11 ? p00 : p11) / 4;
        int32_t p01 = (next_u32() & 1u) ? magnitude : -magnitude;
        int32_t noise = (int32_t)(next_u32() % 1000000u);
        long double expected[3];
        prior.p00_q16_16 = p00; prior.p01_q16_16 = p01; prior.p11_q16_16 = p11;
        reference_diagonal_or_correlated(&prior, kp, kv, noise, expected);
        CHECK(quantiva_kalman2_cov_update_q(&prior, kp, kv, noise, &output));
        CHECK(abs_ld((long double)output.p00_q16_16 - expected[0]) <= 4.0L);
        CHECK(abs_ld((long double)output.p01_q16_16 - expected[1]) <= 4.0L);
        CHECK(abs_ld((long double)output.p11_q16_16 - expected[2]) <= 4.0L);
    }
    return 0;
}

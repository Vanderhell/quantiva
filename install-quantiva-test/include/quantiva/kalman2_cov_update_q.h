#ifndef QUANTIVA_API_KALMAN2_COV_UPDATE_Q_H
#define QUANTIVA_API_KALMAN2_COV_UPDATE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct quantiva_kalman2_cov_q {
    int32_t p00_q16_16;
    int32_t p01_q16_16;
    int32_t p11_q16_16;
} quantiva_kalman2_cov_q;

/* Joseph covariance update for scalar position observation H=[1,0]. */
bool quantiva_kalman2_cov_update_q(const quantiva_kalman2_cov_q *prior,
                             int32_t gain_pos_q16_16,
                             int32_t gain_vel_q16_16,
                             int32_t measurement_variance_q16_16,
                             quantiva_kalman2_cov_q *posterior);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_KALMAN2_COV_UPDATE_Q_H */


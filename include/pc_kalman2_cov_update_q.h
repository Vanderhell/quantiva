#ifndef RM_KALMAN2_COV_UPDATE_Q_H
#define RM_KALMAN2_COV_UPDATE_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct pc_kalman2_cov_q {
    int32_t p00_q16_16;
    int32_t p01_q16_16;
    int32_t p11_q16_16;
} pc_kalman2_cov_q;

/* Joseph covariance update for scalar position observation H=[1,0]. */
bool pc_kalman2_cov_update_q(const pc_kalman2_cov_q *prior,
                             int32_t gain_pos_q16_16,
                             int32_t gain_vel_q16_16,
                             int32_t measurement_variance_q16_16,
                             pc_kalman2_cov_q *posterior);
#endif

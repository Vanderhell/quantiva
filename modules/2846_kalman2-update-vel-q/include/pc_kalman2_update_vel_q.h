#ifndef RM_KALMAN2_UPDATE_VEL_Q_H
#define RM_KALMAN2_UPDATE_VEL_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Apply the signed Q16.16 velocity cross-gain to a position innovation. */
bool pc_kalman2_update_vel_q(int32_t velocity_pred_q16_16,
                             int32_t position_pred_q16_16,
                             int32_t position_meas_q16_16,
                             int32_t velocity_gain_q16_16,
                             int32_t *velocity_next_q16_16);
#endif

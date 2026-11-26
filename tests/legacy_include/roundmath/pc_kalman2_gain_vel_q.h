#ifndef RM_KALMAN2_GAIN_VEL_Q_H
#define RM_KALMAN2_GAIN_VEL_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Compute signed Q16.16 P01/(P00+R), nearest-even, using the full wide sum. */
bool pc_kalman2_gain_vel_q(int32_t p00_q16_16,
                           int32_t p01_q16_16,
                           int32_t measurement_variance_q16_16,
                           int32_t *gain_vel_q16_16);
#endif

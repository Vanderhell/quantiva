#ifndef RM_SCALAR_KALMAN_GAIN_Q_H
#define RM_SCALAR_KALMAN_GAIN_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Compute Q16.16 scalar Kalman gain P/(P+R), nearest-even. */
bool pc_scalar_kalman_gain_q(int32_t prior_variance_q16_16,
                             int32_t measurement_variance_q16_16,
                             int32_t *gain_q16_16);
#endif

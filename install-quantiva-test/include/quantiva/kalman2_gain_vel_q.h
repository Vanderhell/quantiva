#ifndef QUANTIVA_API_KALMAN2_GAIN_VEL_Q_H
#define QUANTIVA_API_KALMAN2_GAIN_VEL_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Compute signed Q16.16 P01/(P00+R), nearest-even, using the full wide sum. */
bool quantiva_kalman2_gain_vel_q(int32_t p00_q16_16,
                           int32_t p01_q16_16,
                           int32_t measurement_variance_q16_16,
                           int32_t *gain_vel_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_KALMAN2_GAIN_VEL_Q_H */


#ifndef QUANTIVA_API_SCALAR_KALMAN_GAIN_Q_H
#define QUANTIVA_API_SCALAR_KALMAN_GAIN_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute Q16.16 scalar Kalman gain P/(P+R), nearest-even. */
bool quantiva_scalar_kalman_gain_q(int32_t prior_variance_q16_16,
                             int32_t measurement_variance_q16_16,
                             int32_t *gain_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SCALAR_KALMAN_GAIN_Q_H */


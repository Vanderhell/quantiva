#ifndef QUANTIVA_API_SCALAR_OUTLIER_GATE_Q_H
#define QUANTIVA_API_SCALAR_OUTLIER_GATE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Scalar H=1 normalized-innovation-squared gate, all inputs Q16.16.
 * Threshold is nonnegative. Invalid inputs leave accepted unchanged. */
bool quantiva_scalar_outlier_gate_q(int32_t predicted_q16_16,
                              int32_t measurement_q16_16,
                              int32_t prior_variance_q16_16,
                              int32_t measurement_variance_q16_16,
                              int32_t nis_threshold_q16_16,
                              bool *accepted);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SCALAR_OUTLIER_GATE_Q_H */


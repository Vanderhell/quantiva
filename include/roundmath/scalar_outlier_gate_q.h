#ifndef RM_SCALAR_OUTLIER_GATE_Q_H
#define RM_SCALAR_OUTLIER_GATE_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Scalar H=1 normalized-innovation-squared gate, all inputs Q16.16.
 * Threshold is nonnegative. Invalid inputs leave accepted unchanged. */
bool pc_scalar_outlier_gate_q(int32_t predicted_q16_16,
                              int32_t measurement_q16_16,
                              int32_t prior_variance_q16_16,
                              int32_t measurement_variance_q16_16,
                              int32_t nis_threshold_q16_16,
                              bool *accepted);
#endif

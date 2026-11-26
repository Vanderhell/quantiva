#include "quantiva/scalar_outlier_gate_q.h"
#include <stddef.h>

bool quantiva_scalar_outlier_gate_q(int32_t predicted_q16_16,
                              int32_t measurement_q16_16,
                              int32_t prior_variance_q16_16,
                              int32_t measurement_variance_q16_16,
                              int32_t nis_threshold_q16_16,
                              bool *accepted)
{
    int64_t innovation;
    uint64_t magnitude, innovation_square, innovation_variance;
    uint64_t allowed_square;
    if (accepted == NULL || prior_variance_q16_16 < 0 ||
        measurement_variance_q16_16 < 0 || nis_threshold_q16_16 < 0) return false;
    innovation_variance = (uint64_t)(uint32_t)prior_variance_q16_16 +
                          (uint64_t)(uint32_t)measurement_variance_q16_16;
    if (innovation_variance == 0u) return false;
    innovation = (int64_t)measurement_q16_16 - (int64_t)predicted_q16_16;
    magnitude = innovation < 0 ? (uint64_t)(-innovation) : (uint64_t)innovation;
    innovation_square = magnitude * magnitude;
    allowed_square = (uint64_t)(uint32_t)nis_threshold_q16_16 * innovation_variance;
    *accepted = innovation_square <= allowed_square;
    return true;
}

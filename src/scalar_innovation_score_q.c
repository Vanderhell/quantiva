#include "quantiva/scalar_innovation_score_q.h"
#include <stddef.h>

bool quantiva_scalar_innovation_score_q(int32_t predicted_q16_16,
                                  int32_t measurement_q16_16,
                                  int32_t prior_variance_q16_16,
                                  int32_t measurement_variance_q16_16,
                                  uint64_t *nis_q16_16)
{
    int64_t innovation;
    uint64_t magnitude, square, denominator, quotient, remainder;
    if (nis_q16_16 == NULL || prior_variance_q16_16 < 0 ||
        measurement_variance_q16_16 < 0) return false;
    denominator = (uint64_t)(uint32_t)prior_variance_q16_16 +
                  (uint64_t)(uint32_t)measurement_variance_q16_16;
    if (denominator == 0u) return false;
    innovation = (int64_t)measurement_q16_16 - (int64_t)predicted_q16_16;
    magnitude = innovation < 0 ? (uint64_t)(-innovation) : (uint64_t)innovation;
    square = magnitude * magnitude;
    quotient = square / denominator;
    remainder = square % denominator;
    if (remainder > denominator / 2u ||
        ((denominator & 1u) == 0u && remainder == denominator / 2u &&
         (quotient & 1u) != 0u)) ++quotient;
    *nis_q16_16 = quotient;
    return true;
}

#include "quantiva/scalar_kalman_gain_q.h"
#include <stddef.h>

bool quantiva_scalar_kalman_gain_q(int32_t prior_variance_q16_16,
                             int32_t measurement_variance_q16_16,
                             int32_t *gain_q16_16)
{
    uint64_t numerator, denominator, quotient, remainder;
    if (gain_q16_16 == NULL || prior_variance_q16_16 < 0 ||
        measurement_variance_q16_16 < 0) return false;
    denominator = (uint64_t)(uint32_t)prior_variance_q16_16 +
                  (uint64_t)(uint32_t)measurement_variance_q16_16;
    if (denominator == 0u) return false;
    numerator = (uint64_t)(uint32_t)prior_variance_q16_16 << 16;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator / 2u ||
        ((denominator & 1u) == 0u && remainder == denominator / 2u &&
         (quotient & 1u) != 0u)) ++quotient;
    if (quotient > 65536u) return false;
    *gain_q16_16 = (int32_t)quotient;
    return true;
}

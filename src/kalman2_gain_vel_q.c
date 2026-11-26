#include "quantiva/kalman2_gain_vel_q.h"

#include <limits.h>
#include <stddef.h>

bool quantiva_kalman2_gain_vel_q(int32_t p00_q16_16,
                           int32_t p01_q16_16,
                           int32_t measurement_variance_q16_16,
                           int32_t *gain_vel_q16_16)
{
    uint64_t denominator, magnitude, quotient, remainder;
    int64_t numerator, result;
    bool negative;

    if (gain_vel_q16_16 == NULL || p00_q16_16 < 0 ||
        measurement_variance_q16_16 < 0) {
        return false;
    }
    denominator = (uint64_t)(uint32_t)p00_q16_16 +
                  (uint64_t)(uint32_t)measurement_variance_q16_16;
    if (denominator == 0u) return false;

    numerator = (int64_t)p01_q16_16 * INT64_C(65536);
    negative = numerator < 0;
    magnitude = negative ? (uint64_t)(-numerator) : (uint64_t)numerator;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    result = negative ? -(int64_t)quotient : (int64_t)quotient;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *gain_vel_q16_16 = (int32_t)result;
    return true;
}

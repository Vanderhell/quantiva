#include "quantiva/scalar_update_q.h"
#include <stddef.h>
#include <limits.h>

bool quantiva_scalar_update_q(int32_t prior_q16_16, int32_t measurement_q16_16,
                        int32_t gain_q16_16, int32_t *updated_q16_16)
{
    int64_t residual, product, delta, result;
    uint64_t magnitude, quotient, remainder;
    bool negative;
    if (updated_q16_16 == NULL || gain_q16_16 < 0 || gain_q16_16 > 65536)
        return false;
    residual = (int64_t)measurement_q16_16 - (int64_t)prior_q16_16;
    product = residual * (int64_t)gain_q16_16;
    negative = product < 0;
    magnitude = negative ? (uint64_t)(-product) : (uint64_t)product;
    quotient = magnitude >> 16;
    remainder = magnitude & UINT64_C(0xffff);
    if (remainder > UINT64_C(0x8000) ||
        (remainder == UINT64_C(0x8000) && (quotient & 1u) != 0u))
        ++quotient;
    delta = negative ? -(int64_t)quotient : (int64_t)quotient;
    result = (int64_t)prior_q16_16 + delta;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *updated_q16_16 = (int32_t)result;
    return true;
}

#include "quantiva/ratio_from_q.h"
#include <stddef.h>

bool quantiva_ratio_from_q(uint32_t q_value, unsigned fractional_bits,
                     uint32_t *numerator, uint64_t *denominator)
{
    unsigned reduction = 0u;
    uint32_t n = q_value;
    uint64_t d;
    if (numerator == NULL || denominator == NULL ||
        (void *)numerator == (void *)denominator || fractional_bits > 32u)
        return false;
    if (n == 0u) {
        *numerator = 0u;
        *denominator = 1u;
        return true;
    }
    while (reduction < fractional_bits && (n & 1u) == 0u) {
        n >>= 1;
        ++reduction;
    }
    d = UINT64_C(1) << (fractional_bits - reduction);
    *numerator = n;
    *denominator = d;
    return true;
}

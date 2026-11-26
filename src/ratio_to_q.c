#include "quantiva/ratio_to_q.h"
#include <stddef.h>

bool quantiva_ratio_to_q(uint32_t numerator, uint32_t denominator,
                   unsigned fractional_bits, uint32_t *q_value)
{
    uint64_t scaled, quotient, remainder, twice_remainder;
    if (q_value == NULL || denominator == 0u || fractional_bits > 32u)
        return false;
    scaled = (uint64_t)numerator << fractional_bits;
    quotient = scaled / denominator;
    remainder = scaled % denominator;
    twice_remainder = remainder * 2u;
    if (twice_remainder > denominator ||
        (twice_remainder == denominator && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *q_value = (uint32_t)quotient;
    return true;
}

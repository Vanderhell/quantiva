#include "quantiva/q64_reciprocal.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

bool quantiva_q64_reciprocal(int64_t raw, unsigned fractional_bits, int64_t *result)
{
    const bool negative = raw < 0;
    const uint64_t divisor = negative ? UINT64_C(0) - (uint64_t)raw
                                      : (uint64_t)raw;
    uint64_t remainder = 0u;
    uint64_t quotient_low = 0u;
    uint64_t quotient_high = 0u;
    unsigned remaining;

    if (result == NULL || raw == 0 || fractional_bits > 63u) return false;

    for (remaining = 128u; remaining > 0u; --remaining) {
        const unsigned bit_index = remaining - 1u;
        const uint64_t input_bit = (bit_index == 2u * fractional_bits) ? 1u : 0u;
        uint64_t quotient_bit = 0u;
        remainder = remainder * 2u + input_bit;
        if (remainder >= divisor) {
            remainder -= divisor;
            quotient_bit = 1u;
        }
        quotient_high = (quotient_high << 1u) | (quotient_low >> 63u);
        quotient_low = (quotient_low << 1u) | quotient_bit;
    }

    if (remainder > divisor - remainder ||
        (remainder == divisor - remainder && (quotient_low & 1u) != 0u)) {
        ++quotient_low;
        if (quotient_low == 0u) ++quotient_high;
    }

    if (quotient_high != 0u ||
        (!negative && quotient_low > (uint64_t)INT64_MAX) ||
        (negative && quotient_low > (UINT64_C(1) << 63u))) return false;

    if (negative) {
        *result = quotient_low == (UINT64_C(1) << 63u)
                      ? INT64_MIN : -(int64_t)quotient_low;
    } else {
        *result = (int64_t)quotient_low;
    }
    return true;
}

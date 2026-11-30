#include "quantiva/q_decimal_places.h"
#include "internal/bit_support.h"
#include <stddef.h>

bool quantiva_q_decimal_places(int64_t raw, unsigned fractional_bits,
                         unsigned *places)
{
    uint64_t magnitude;
    uint32_t trailing;
    if (places == NULL || fractional_bits > 63u) return false;
    if (raw == 0 || fractional_bits == 0u) {
        *places = 0u;
        return true;
    }
    magnitude = raw < 0 ? (uint64_t)(-(raw + 1)) + UINT64_C(1)
                        : (uint64_t)raw;
    trailing = quantiva_internal_ctz_u64(magnitude);
    if (trailing > fractional_bits) trailing = fractional_bits;
    *places = fractional_bits - trailing;
    return true;
}

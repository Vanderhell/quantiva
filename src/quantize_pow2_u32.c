#include "quantiva/quantize_pow2_u32.h"
#include <stddef.h>

bool quantiva_quantize_pow2_u32(uint32_t value, unsigned shift,
                          uint32_t *quantized)
{
    uint32_t q, remainder, mask, half;
    uint64_t result;
    if (quantized == NULL || shift > 31u) return false;
    if (shift == 0u) {
        *quantized = value;
        return true;
    }
    mask = (UINT32_C(1) << shift) - 1u;
    half = UINT32_C(1) << (shift - 1u);
    q = value >> shift;
    remainder = value & mask;
    if (remainder > half ||
        (remainder == half && (q & 1u) != 0u)) ++q;
    result = (uint64_t)q << shift;
    if (result > UINT32_MAX) return false;
    *quantized = (uint32_t)result;
    return true;
}

#include "quantiva/quantize_unsigned_u32.h"
#include <stddef.h>

bool quantiva_quantize_unsigned_u32(uint32_t value, uint32_t step,
                              uint32_t *quantized)
{
    uint64_t q, remainder, twice, result;
    if (quantized == NULL || step == 0u) return false;
    q = value / step;
    remainder = value % step;
    twice = remainder * 2u;
    if (twice > step || (twice == step && (q & 1u) != 0u)) ++q;
    result = q * step;
    if (result > UINT32_MAX) return false;
    *quantized = (uint32_t)result;
    return true;
}

#include "quantiva/quantize_log2_u32.h"
#include <stddef.h>

bool quantiva_quantize_log2_u32(uint32_t value, uint32_t *quantized)
{
    uint32_t reduced, lower;
    unsigned exponent = 0u;
    uint64_t squared, threshold, upper;
    if (quantized == NULL || value == 0u) return false;
    reduced = value;
    while (reduced > 1u) {
        reduced >>= 1;
        ++exponent;
    }
    lower = UINT32_C(1) << exponent;
    squared = (uint64_t)value * value;
    threshold = UINT64_C(1) << (2u * exponent + 1u);
    if (squared <= threshold) {
        *quantized = lower;
        return true;
    }
    upper = (uint64_t)lower << 1;
    if (upper > UINT32_MAX) return false;
    *quantized = (uint32_t)upper;
    return true;
}

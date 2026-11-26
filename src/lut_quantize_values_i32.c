#include <stddef.h>
#include "quantiva/lut_quantize_values_i32.h"

bool quantiva_lut_quantize_values_i32(const int32_t *input, size_t count,
                                int32_t lower, int32_t upper, uint32_t levels,
                                uint16_t *output)
{
    size_t i;
    uint64_t span;
    if (lower >= upper || levels < 2u || levels > 65536u ||
        (count != 0u && (input == NULL || output == NULL))) return false;
    span = (uint64_t)((int64_t)upper - (int64_t)lower);
    for (i = 0u; i < count; ++i) {
        if (input[i] < lower || input[i] > upper) return false;
    }
    for (i = 0u; i < count; ++i) {
        uint64_t offset = (uint64_t)((int64_t)input[i] - (int64_t)lower);
        uint64_t numerator = offset * (uint64_t)(levels - 1u);
        uint64_t quotient = numerator / span;
        uint64_t remainder = numerator % span;
        if (remainder > span - remainder ||
            (remainder == span - remainder && (quotient & 1u) != 0u)) ++quotient;
        output[i] = (uint16_t)quotient;
    }
    return true;
}

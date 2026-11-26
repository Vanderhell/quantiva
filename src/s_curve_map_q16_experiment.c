#include "quantiva/s_curve_map_q.h"
#include <stddef.h>

bool quantiva_s_curve_map_q16_experiment(uint32_t input_q16, uint32_t *out_q16)
{
    uint64_t x, numerator, quotient;
    uint32_t remainder;
    if (out_q16 == NULL || input_q16 > UINT32_C(65536)) return false;
    x = input_q16;
    numerator = x * x * (UINT64_C(196608) - 2u * x);
    quotient = numerator >> 32;
    remainder = (uint32_t)numerator;
    if (remainder > UINT32_C(0x80000000) ||
        (remainder == UINT32_C(0x80000000) && (quotient & 1u) != 0u)) ++quotient;
    *out_q16 = (uint32_t)quotient;
    return true;
}

#include "quantiva/q_ratio_to_ppm.h"

bool quantiva_q_ratio_to_ppm(int32_t ratio_raw, unsigned fractional_bits, int64_t *ppm)
{
    int64_t numerator, result;
    uint64_t magnitude, quotient, remainder, denominator;
    if (ppm == 0 || fractional_bits > 31u) return false;
    numerator = (int64_t)ratio_raw * INT64_C(1000000);
    magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    denominator = UINT64_C(1) << fractional_bits;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u))
        ++quotient;
    result = (int64_t)quotient;
    if (numerator < 0) result = -result;
    *ppm = result;
    return true;
}

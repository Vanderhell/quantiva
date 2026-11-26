#include "quantiva/q_ppm_to_ratio.h"

bool quantiva_q_ppm_to_ratio(int64_t ppm_raw, int64_t *ratio_raw)
{
    uint64_t magnitude, quotient, remainder;
    int64_t result;
    if (ratio_raw == 0) return false;
    magnitude = ppm_raw < 0
        ? (uint64_t)(-(ppm_raw + INT64_C(1))) + UINT64_C(1)
        : (uint64_t)ppm_raw;
    quotient = magnitude / UINT64_C(1000000);
    remainder = magnitude % UINT64_C(1000000);
    if (remainder > UINT64_C(500000) ||
        (remainder == UINT64_C(500000) && (quotient & UINT64_C(1)) != 0u))
        ++quotient;
    result = (int64_t)quotient;
    if (ppm_raw < 0) result = -result;
    *ratio_raw = result;
    return true;
}

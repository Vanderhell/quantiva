#include "quantiva/q_percent_to_ratio.h"

bool quantiva_q_percent_to_ratio(int64_t percent_raw, int64_t *ratio_raw)
{
    uint64_t magnitude;
    uint64_t quotient;
    uint64_t remainder;
    int64_t result;

    if (ratio_raw == 0) {
        return false;
    }

    magnitude = percent_raw < 0
        ? (uint64_t)(-(percent_raw + INT64_C(1))) + UINT64_C(1)
        : (uint64_t)percent_raw;
    quotient = magnitude / UINT64_C(100);
    remainder = magnitude % UINT64_C(100);
    if (remainder > UINT64_C(50) ||
        (remainder == UINT64_C(50) && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    result = (int64_t)quotient;
    if (percent_raw < 0) {
        result = -result;
    }
    *ratio_raw = result;
    return true;
}

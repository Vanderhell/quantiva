#include "quantiva/q_permille_to_ratio.h"

bool quantiva_q_permille_to_ratio(int64_t permille_raw, int64_t *ratio_raw)
{
    uint64_t magnitude;
    uint64_t quotient;
    uint64_t remainder;
    int64_t result;

    if (ratio_raw == 0) {
        return false;
    }

    magnitude = permille_raw < 0
        ? (uint64_t)(-(permille_raw + INT64_C(1))) + UINT64_C(1)
        : (uint64_t)permille_raw;
    quotient = magnitude / UINT64_C(1000);
    remainder = magnitude % UINT64_C(1000);
    if (remainder > UINT64_C(500) ||
        (remainder == UINT64_C(500) && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    result = (int64_t)quotient;
    if (permille_raw < 0) {
        result = -result;
    }
    *ratio_raw = result;
    return true;
}

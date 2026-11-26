#include "quantiva/cpx_mag_q.h"
#include <stddef.h>

static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t low = 0u;
    uint64_t high = UINT64_C(3037000500);
    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * middle <= value) low = middle;
        else high = middle;
    }
    return low;
}

bool quantiva_cpx_mag_q(const quantiva_cpx_q *value, uint32_t *magnitude_q)
{
    int64_t real, imag;
    uint64_t squared, root, delta;
    if (value == NULL || magnitude_q == NULL) return false;
    real = value->real;
    imag = value->imag;
    squared = (uint64_t)(real * real) + (uint64_t)(imag * imag);
    root = isqrt_u64(squared);
    delta = squared - root * root;
    /* Integer squared values cannot be exactly a half-integer root. */
    if (delta > root) ++root;
    *magnitude_q = (uint32_t)root;
    return true;
}

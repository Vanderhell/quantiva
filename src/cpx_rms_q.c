#include "quantiva/cpx_rms_q.h"

#include <stddef.h>

static void add_square(uint64_t *low, uint64_t *high, int32_t value)
{
    const int64_t wide = value;
    const uint64_t square = (uint64_t)(wide * wide);
    const uint64_t previous = *low;
    *low += square;
    if (*low < previous) ++*high;
}

static uint64_t isqrt_floor_u64(uint64_t value)
{
    uint64_t low = 0u;
    uint64_t high = UINT64_C(3037000501);
    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * middle <= value) low = middle;
        else high = middle;
    }
    return low;
}

bool quantiva_cpx_rms_q(const quantiva_cpx_q *samples, uint32_t count, uint32_t *rms)
{
    uint64_t sum_low = 0u, sum_high = 0u;
    uint64_t quotient = 0u, remainder, root, delta;
    uint32_t i;
    unsigned bit;
    if (samples == NULL || count == 0u || rms == NULL) return false;
    for (i = 0u; i < count; ++i) {
        add_square(&sum_low, &sum_high, samples[i].real);
        add_square(&sum_low, &sum_high, samples[i].imag);
    }

    /* sum_high < count because each complex power is at most 2^63. */
    remainder = sum_high;
    for (bit = 64u; bit > 0u; --bit) {
        remainder = (remainder << 1) |
                    ((sum_low >> (bit - 1u)) & UINT64_C(1));
        if (remainder >= count) {
            remainder -= count;
            quotient |= UINT64_C(1) << (bit - 1u);
        }
    }

    root = isqrt_floor_u64(quotient);
    delta = quotient - root * root;
    if (delta > root ||
        (delta == root &&
         (remainder * 4u > count ||
          (remainder * 4u == count && (root & 1u) != 0u)))) {
        ++root;
    }
    *rms = (uint32_t)root;
    return true;
}

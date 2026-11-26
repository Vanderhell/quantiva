#include "quantiva/q64_sqrt.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

static unsigned radicand_pair(uint64_t raw, unsigned fractional_bits,
                              unsigned pair_index)
{
    unsigned pair = 0u;
    unsigned bit;
    for (bit = 0u; bit < 2u; ++bit) {
        const unsigned position = pair_index * 2u + bit;
        if (position >= fractional_bits &&
            position - fractional_bits < 63u) {
            pair |= (unsigned)((raw >> (position - fractional_bits)) & 1u) << bit;
        }
    }
    return pair;
}

bool quantiva_q64_sqrt(int64_t raw, unsigned fractional_bits, int64_t *result)
{
    uint64_t root = 0u;
    uint64_t remainder_low = 0u;
    uint64_t remainder_high = 0u;
    unsigned remaining;

    if (result == NULL || raw < 0 || fractional_bits > 63u) return false;

    for (remaining = 63u; remaining > 0u; --remaining) {
        const unsigned pair_index = remaining - 1u;
        const unsigned pair = radicand_pair((uint64_t)raw, fractional_bits,
                                            pair_index);
        const uint64_t next_low = (remainder_low << 2u) | pair;
        const uint64_t next_high = (remainder_high << 2u) |
                                   (remainder_low >> 62u);
        const uint64_t trial_low = (root << 2u) | 1u;
        const uint64_t trial_high = root >> 62u;
        uint64_t new_low = next_low;
        uint64_t new_high = next_high;

        if (next_high > trial_high ||
            (next_high == trial_high && next_low >= trial_low)) {
            const uint64_t borrow = (next_low < trial_low) ? 1u : 0u;
            new_low -= trial_low;
            new_high -= trial_high + borrow;
            root = (root << 1u) | 1u;
        } else {
            root <<= 1u;
        }
        remainder_low = new_low;
        remainder_high = new_high;
    }

    /* For an integer radicand, sqrt lies above the midpoint iff remainder > root. */
    if (remainder_high != 0u || remainder_low > root) ++root;
    if (root > (uint64_t)INT64_MAX) return false;
    *result = (int64_t)root;
    return true;
}

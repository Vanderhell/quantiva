#include <stdbool.h>
#include <stdint.h>

static unsigned popcount32(uint32_t x)
{
    x -= (x >> 1u) & UINT32_C(0x55555555);
    x = (x & UINT32_C(0x33333333)) + ((x >> 2u) & UINT32_C(0x33333333));
    x = (x + (x >> 4u)) & UINT32_C(0x0F0F0F0F);
    x += x >> 8u;
    x += x >> 16u;
    return (unsigned)(x & UINT32_C(0x3F));
}

bool quantiva_jaccard_bits_q_experiment(uint32_t a, uint32_t b, unsigned bit_count,
                                  uint32_t *score_q16)
{
    uint32_t mask, intersection, union_count, numerator, quotient, remainder;
    if (score_q16 == 0 || bit_count == 0u || bit_count > 32u) return false;
    mask = bit_count == 32u ? UINT32_MAX : ((UINT32_C(1) << bit_count) - 1u);
    a &= mask;
    b &= mask;
    union_count = popcount32(a | b);
    if (union_count == 0u) {
        *score_q16 = UINT32_C(65536);
        return true;
    }
    intersection = popcount32(a & b);
    numerator = intersection * UINT32_C(65536);
    quotient = numerator / union_count;
    remainder = numerator % union_count;
    if (remainder > union_count - remainder ||
        (remainder == union_count - remainder && (quotient & 1u) != 0u)) ++quotient;
    *score_q16 = quotient;
    return true;
}

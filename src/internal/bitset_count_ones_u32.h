#ifndef QUANTIVA_INTERNAL_BITSET_COUNT_ONES_U32_H
#define QUANTIVA_INTERNAL_BITSET_COUNT_ONES_U32_H

#include <stdint.h>

static inline uint32_t quantiva_internal_bitset_count_ones_u32(uint32_t word)
{
    word -= (word >> 1u) & UINT32_C(0x55555555);
    word = (word & UINT32_C(0x33333333)) +
           ((word >> 2u) & UINT32_C(0x33333333));
    word = (word + (word >> 4u)) & UINT32_C(0x0F0F0F0F);
    word += word >> 8u;
    word += word >> 16u;
    return word & UINT32_C(0x3F);
}

#endif /* QUANTIVA_INTERNAL_BITSET_COUNT_ONES_U32_H */

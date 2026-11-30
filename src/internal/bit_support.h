#ifndef QUANTIVA_INTERNAL_BIT_SUPPORT_H
#define QUANTIVA_INTERNAL_BIT_SUPPORT_H

#include <stdint.h>

/* Private trailing-zero count support; zero maps to the word width. */
static inline uint32_t quantiva_internal_ctz_u64(uint64_t value)
{
    uint32_t count = 0u;
    if (value == UINT64_C(0)) return 64u;
    if ((value & UINT64_C(0xFFFFFFFF)) == 0u) { count += 32u; value >>= 32; }
    if ((value & UINT64_C(0xFFFF)) == 0u) { count += 16u; value >>= 16; }
    if ((value & UINT64_C(0xFF)) == 0u) { count += 8u; value >>= 8; }
    if ((value & UINT64_C(0xF)) == 0u) { count += 4u; value >>= 4; }
    if ((value & UINT64_C(0x3)) == 0u) { count += 2u; value >>= 2; }
    if ((value & UINT64_C(0x1)) == 0u) ++count;
    return count;
}

#endif

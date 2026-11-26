#include "quantiva/mod_lerp_u32.h"
#include <stddef.h>

bool quantiva_mod_lerp_u32(uint32_t from, uint32_t to, uint64_t fraction_q32,
                     uint32_t *value)
{
    uint32_t distance;
    uint64_t product;
    if (value == NULL || fraction_q32 > (UINT64_C(1) << 32)) return false;
    distance = to - from;
    product = (uint64_t)distance * fraction_q32;
    *value = from + (uint32_t)(product >> 32);
    return true;
}

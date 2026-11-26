#include "quantiva/queue_age_max_u32.h"

#include <stddef.h>

bool quantiva_queue_age_max_u32(uint32_t now, const uint32_t *enqueue_ticks,
                          size_t count, uint32_t *max_age)
{
    uint32_t result = 0u;
    if (enqueue_ticks == NULL || count == 0u || max_age == NULL) return false;
    for (size_t i = 0u; i < count; ++i) {
        const uint32_t age = now - enqueue_ticks[i];
        if (age >= UINT32_C(0x80000000)) return false;
        if (age > result) result = age;
    }
    *max_age = result;
    return true;
}

#include "quantiva/queue_headroom_u32.h"

#include <stddef.h>

bool quantiva_queue_headroom_u32(uint32_t capacity, uint32_t used,
                           uint32_t *headroom)
{
    if (headroom == NULL || capacity == 0u || used > capacity) return false;
    *headroom = capacity - used;
    return true;
}

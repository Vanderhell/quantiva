#ifndef RM_QUEUE_HEADROOM_U32_H
#define RM_QUEUE_HEADROOM_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Return capacity-used. Require capacity>0 and used<=capacity; failure preserves
 * *headroom. */
bool pc_queue_headroom_u32(uint32_t capacity, uint32_t used,
                          uint32_t *headroom);

#endif

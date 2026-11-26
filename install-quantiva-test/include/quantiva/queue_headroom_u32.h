#ifndef QUANTIVA_API_QUEUE_HEADROOM_U32_H
#define QUANTIVA_API_QUEUE_HEADROOM_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return capacity-used. Require capacity>0 and used<=capacity; failure preserves
 * *headroom. */
bool quantiva_queue_headroom_u32(uint32_t capacity, uint32_t used,
                          uint32_t *headroom);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUEUE_HEADROOM_U32_H */


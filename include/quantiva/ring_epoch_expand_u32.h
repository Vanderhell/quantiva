#ifndef QUANTIVA_API_RING_EPOCH_EXPAND_U32_H
#define QUANTIVA_API_RING_EPOCH_EXPAND_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Expand a raw uint32 counter to its nearest representable uint64 epoch. */
bool quantiva_ring_epoch_expand_u32(uint64_t reference, uint32_t raw,
                              uint64_t *expanded);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RING_EPOCH_EXPAND_U32_H */


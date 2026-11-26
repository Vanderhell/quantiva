#ifndef RM_RING_EPOCH_EXPAND_U32_H
#define RM_RING_EPOCH_EXPAND_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Expand a raw uint32 counter to its nearest representable uint64 epoch. */
bool pc_ring_epoch_expand_u32(uint64_t reference, uint32_t raw,
                              uint64_t *expanded);
#endif

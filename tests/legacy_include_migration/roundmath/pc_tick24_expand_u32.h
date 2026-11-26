#ifndef RM_TICK24_EXPAND_U32_H
#define RM_TICK24_EXPAND_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Expand a raw 24-bit tick to its unique nearest uint32 epoch.
 * Requires true separation <2^23 ticks; raw values above 0xffffff,
 * antipodes, and unrepresentable endpoints fail without changing output. */
bool pc_tick24_expand_u32(uint32_t reference, uint32_t raw24,
                          uint32_t *expanded);
#endif

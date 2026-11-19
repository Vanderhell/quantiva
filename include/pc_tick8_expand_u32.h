#ifndef RM_TICK8_EXPAND_U32_H
#define RM_TICK8_EXPAND_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Expand an 8-bit wrapping tick to its unique nearest uint32 epoch.
 * Requires true reference/sample separation <128 ticks; rejects antipode
 * and uint32 endpoint overflow/underflow, preserving output on failure. */
bool pc_tick8_expand_u32(uint32_t reference, uint8_t raw,
                         uint32_t *expanded);
#endif

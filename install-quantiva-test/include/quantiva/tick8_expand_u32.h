#ifndef QUANTIVA_API_TICK8_EXPAND_U32_H
#define QUANTIVA_API_TICK8_EXPAND_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Expand an 8-bit wrapping tick to its unique nearest uint32 epoch.
 * Requires true reference/sample separation <128 ticks; rejects antipode
 * and uint32 endpoint overflow/underflow, preserving output on failure. */
bool quantiva_tick8_expand_u32(uint32_t reference, uint8_t raw,
                         uint32_t *expanded);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_TICK8_EXPAND_U32_H */


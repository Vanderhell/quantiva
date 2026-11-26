#ifndef QUANTIVA_API_TICK24_EXPAND_U32_H
#define QUANTIVA_API_TICK24_EXPAND_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Expand a raw 24-bit tick to its unique nearest uint32 epoch.
 * Requires true separation <2^23 ticks; raw values above 0xffffff,
 * antipodes, and unrepresentable endpoints fail without changing output. */
bool quantiva_tick24_expand_u32(uint32_t reference, uint32_t raw24,
                          uint32_t *expanded);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_TICK24_EXPAND_U32_H */


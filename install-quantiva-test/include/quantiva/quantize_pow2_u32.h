#ifndef QUANTIVA_API_QUANTIZE_POW2_U32_H
#define QUANTIVA_API_QUANTIZE_POW2_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Nearest multiple of 2^shift, ties to even. */
bool quantiva_quantize_pow2_u32(uint32_t value, unsigned shift,
                          uint32_t *quantized);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUANTIZE_POW2_U32_H */


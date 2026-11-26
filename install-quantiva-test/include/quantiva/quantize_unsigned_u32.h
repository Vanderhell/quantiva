#ifndef QUANTIVA_API_QUANTIZE_UNSIGNED_U32_H
#define QUANTIVA_API_QUANTIZE_UNSIGNED_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Nearest unsigned multiple, ties to even; false on zero step or overflow. */
bool quantiva_quantize_unsigned_u32(uint32_t value, uint32_t step,
                              uint32_t *quantized);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUANTIZE_UNSIGNED_U32_H */


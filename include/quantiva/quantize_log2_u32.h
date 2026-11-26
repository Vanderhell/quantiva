#ifndef QUANTIVA_API_QUANTIZE_LOG2_U32_H
#define QUANTIVA_API_QUANTIZE_LOG2_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Select the nearest power of two by logarithmic distance. */
bool quantiva_quantize_log2_u32(uint32_t value, uint32_t *quantized);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUANTIZE_LOG2_U32_H */


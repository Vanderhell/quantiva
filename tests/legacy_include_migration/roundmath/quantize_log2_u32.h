#ifndef RM_QUANTIZE_LOG2_U32_H
#define RM_QUANTIZE_LOG2_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Select the nearest power of two by logarithmic distance. */
bool pc_quantize_log2_u32(uint32_t value, uint32_t *quantized);
#endif

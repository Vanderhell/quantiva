#ifndef RM_QUANTIZE_POW2_U32_H
#define RM_QUANTIZE_POW2_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Nearest multiple of 2^shift, ties to even. */
bool pc_quantize_pow2_u32(uint32_t value, unsigned shift,
                          uint32_t *quantized);
#endif

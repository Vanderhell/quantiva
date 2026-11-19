#ifndef RM_QUANTIZE_UNSIGNED_U32_H
#define RM_QUANTIZE_UNSIGNED_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Nearest unsigned multiple, ties to even; false on zero step or overflow. */
bool pc_quantize_unsigned_u32(uint32_t value, uint32_t step,
                              uint32_t *quantized);
#endif

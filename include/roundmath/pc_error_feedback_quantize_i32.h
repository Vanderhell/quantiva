#ifndef RM_ERROR_FEEDBACK_QUANTIZE_I32_H
#define RM_ERROR_FEEDBACK_QUANTIZE_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Error-feedback nearest-step quantization; residual is caller-owned. */
bool pc_error_feedback_quantize_i32(int32_t input, int32_t step,
                                    int32_t *residual, int32_t *quantized);
#endif

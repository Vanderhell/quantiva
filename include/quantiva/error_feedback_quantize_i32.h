#ifndef QUANTIVA_API_ERROR_FEEDBACK_QUANTIZE_I32_H
#define QUANTIVA_API_ERROR_FEEDBACK_QUANTIZE_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Error-feedback nearest-step quantization; residual is caller-owned. */
bool quantiva_error_feedback_quantize_i32(int32_t input, int32_t step,
                                    int32_t *residual, int32_t *quantized);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ERROR_FEEDBACK_QUANTIZE_I32_H */


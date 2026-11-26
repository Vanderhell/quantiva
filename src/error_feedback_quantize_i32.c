#include "quantiva/error_feedback_quantize_i32.h"
#include <stddef.h>

bool quantiva_error_feedback_quantize_i32(int32_t input, int32_t step,
                                    int32_t *residual, int32_t *quantized)
{
    int64_t adjusted, q, r, rounded, next_residual;
    if (residual == NULL || quantized == NULL || step <= 0) return false;
    adjusted = (int64_t)input + *residual;
    q = adjusted / step;
    r = adjusted % step;
    if (r < 0) { --q; r += step; }
    if (r > step / 2 || ((step % 2) == 0 && r == step / 2 && q % 2 != 0)) ++q;
    rounded = q * step;
    next_residual = adjusted - rounded;
    if (rounded < INT32_MIN || rounded > INT32_MAX ||
        next_residual < INT32_MIN || next_residual > INT32_MAX) return false;
    *quantized = (int32_t)rounded;
    *residual = (int32_t)next_residual;
    return true;
}

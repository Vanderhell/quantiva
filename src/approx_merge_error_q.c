#include <stddef.h>
#include "quantiva/approx_merge_error_q.h"

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-value) : (uint64_t)value;
}

bool quantiva_approx_merge_error_q(const uint16_t *x, const int32_t *y, size_t count,
                             quantiva_approx_merge_error_q_result *result)
{
    size_t i;
    uint32_t span;
    uint64_t maximum = 0u;
    quantiva_approx_merge_error_q_result local;
    if (x == NULL || y == NULL || result == NULL || count < 2u || count > 256u) return false;
    for (i = 1u; i < count; ++i) if (x[i] <= x[i - 1u]) return false;
    span = (uint32_t)x[count - 1u] - (uint32_t)x[0];
    for (i = 1u; i + 1u < count; ++i) {
        uint32_t left = (uint32_t)x[i] - (uint32_t)x[0];
        uint32_t right = (uint32_t)x[count - 1u] - (uint32_t)x[i];
        int64_t residual = (int64_t)y[i] * span -
                           (int64_t)y[0] * right -
                           (int64_t)y[count - 1u] * left;
        uint64_t error = magnitude_i64(residual);
        if (error > maximum) maximum = error;
    }
    local.numerator = maximum;
    local.denominator = span;
    *result = local;
    return true;
}

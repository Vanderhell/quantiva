#include "quantiva/approx_max_error_q.h"
#include <stddef.h>

bool quantiva_approx_max_error_q(const int32_t *reference, const int32_t *approximation,
                           size_t count, uint32_t *max_error)
{
    size_t i;
    uint32_t maximum = 0u;
    if (reference == NULL || approximation == NULL || max_error == NULL ||
        count == 0u || count > 65536u) return false;
    for (i = 0u; i < count; ++i) {
        int64_t difference = (int64_t)reference[i] - (int64_t)approximation[i];
        uint64_t magnitude = difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
        if (magnitude > maximum) maximum = (uint32_t)magnitude;
    }
    *max_error = maximum;
    return true;
}

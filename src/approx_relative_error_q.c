#include "quantiva/approx_relative_error_q.h"
#include <stddef.h>

bool quantiva_approx_relative_error_q(const int32_t *reference, const int32_t *approximation,
                                size_t count, quantiva_approx_relative_error_q_result *result)
{
    size_t i;
    quantiva_approx_relative_error_q_result maximum = { 0u, 1u };
    if (reference == NULL || approximation == NULL || result == NULL ||
        count == 0u || count > 65536u) return false;
    for (i = 0u; i < count; ++i) if (reference[i] == 0) return false;
    for (i = 0u; i < count; ++i) {
        int64_t difference = (int64_t)approximation[i] - (int64_t)reference[i];
        uint64_t numerator = difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
        int64_t ref = reference[i];
        uint64_t denominator = (uint64_t)(ref < 0 ? -ref : ref);
        if (numerator * maximum.denominator > (uint64_t)maximum.numerator * denominator) {
            maximum.numerator = (uint32_t)numerator;
            maximum.denominator = (uint32_t)denominator;
        }
    }
    *result = maximum;
    return true;
}

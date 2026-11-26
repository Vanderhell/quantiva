#include <stddef.h>
#include "quantiva/approx_convexity_check_q.h"

bool quantiva_approx_convexity_check_q(const int32_t *values, size_t count)
{
    size_t i;
    int64_t previous_difference;
    if (count > 65536u || (values == NULL && count != 0u)) return false;
    if (count < 3u) return true;
    previous_difference = (int64_t)values[1] - (int64_t)values[0];
    for (i = 2u; i < count; ++i) {
        int64_t difference = (int64_t)values[i] - (int64_t)values[i - 1u];
        if (difference < previous_difference) return false;
        previous_difference = difference;
    }
    return true;
}

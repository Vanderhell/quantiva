#include "quantiva/q_shift_sat.h"
#include <limits.h>

int32_t quantiva_q_shift_sat_i32_experiment(int32_t x, unsigned shift)
{
    uint32_t magnitude;
    uint32_t limit;

    if (x == 0) return 0;
    if (shift >= 31u) return x < 0 ? INT32_MIN : INT32_MAX;

    if (x > 0) {
        if ((uint32_t)x > ((uint32_t)INT32_MAX >> shift)) return INT32_MAX;
        return (int32_t)((uint32_t)x << shift);
    }

    magnitude = 0u - (uint32_t)x;
    limit = UINT32_C(1) << (31u - shift);
    if (magnitude >= limit) return INT32_MIN;
    return -(int32_t)(magnitude << shift);
}

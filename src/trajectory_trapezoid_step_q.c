#include "quantiva/trajectory_trapezoid_step_q.h"
#include <limits.h>
#include <stddef.h>
bool quantiva_trajectory_trapezoid_step_q(int32_t p, int32_t v0, int32_t v1,
                                    uint32_t dt, int32_t *out)
{
    int64_t sum, numerator, q, rem, result;
    bool negative;
    if (out == NULL || dt > 65535u) return false;
    sum = (int64_t)v0 + v1;
    numerator = (int64_t)p * INT64_C(2000000) + sum * (int64_t)dt;
    negative = numerator < 0;
    q = (negative ? -numerator : numerator) / INT64_C(2000000);
    rem = (negative ? -numerator : numerator) % INT64_C(2000000);
    if (rem > 1000000 || (rem == 1000000 && (q & 1) != 0)) ++q;
    result = negative ? -q : q;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *out = (int32_t)result;
    return true;
}

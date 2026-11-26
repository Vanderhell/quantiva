#include "quantiva/required_accel_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
static int64_t square_i32(int32_t x) { return (int64_t)x * (int64_t)x; }
bool quantiva_required_accel_q(int32_t initial_velocity_q16_16_per_s,
                         int32_t target_velocity_q16_16_per_s,
                         int32_t displacement_q16_16,
                         int32_t *acceleration_q16_16_per_s2)
{
    const int64_t numerator = square_i32(target_velocity_q16_16_per_s) - square_i32(initial_velocity_q16_16_per_s);
    const int64_t denominator = (int64_t)displacement_q16_16 * INT64_C(2);
    const bool negative = (numerator < 0) != (denominator < 0);
    const uint64_t n = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    const uint64_t d = denominator < 0 ? (uint64_t)(-denominator) : (uint64_t)denominator;
    uint64_t q, r;
    int64_t result;
    if (acceleration_q16_16_per_s2 == NULL || displacement_q16_16 == 0) return false;
    q = n / d; r = n % d;
    if (r > d / 2u || (d % 2u == 0u && r == d / 2u && (q & 1u) != 0u)) ++q;
    result = negative ? -(int64_t)q : (int64_t)q;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *acceleration_q16_16_per_s2 = (int32_t)result;
    return true;
}

#include "quantiva/touch_velocity_q.h"

#include <limits.h>
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + UINT64_C(1) : (uint64_t)value;
}

static bool rate_q16(int32_t start, int32_t current, uint32_t elapsed,
                     int32_t *result)
{
    const int64_t delta = (int64_t)current - (int64_t)start;
    const int64_t numerator = delta * INT64_C(1000000);
    const bool negative = numerator < 0;
    const uint64_t magnitude = magnitude_i64(numerator);
    uint64_t quotient = magnitude / elapsed;
    const uint64_t remainder = magnitude % elapsed;
    int64_t signed_result;
    if (remainder > (uint64_t)elapsed - remainder ||
        (remainder == (uint64_t)elapsed - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    signed_result = negative ? -(int64_t)quotient : (int64_t)quotient;
    if (signed_result < INT32_MIN || signed_result > INT32_MAX) return false;
    *result = (int32_t)signed_result;
    return true;
}

bool quantiva_touch_velocity_q(int32_t start_x_q16_16, int32_t start_y_q16_16,
                         int32_t current_x_q16_16, int32_t current_y_q16_16,
                         uint32_t start_time_us, uint32_t now_us,
                         int32_t *velocity_x_q16_16_per_s,
                         int32_t *velocity_y_q16_16_per_s)
{
    const uint32_t elapsed = now_us - start_time_us;
    int32_t vx, vy;
    if (velocity_x_q16_16_per_s == NULL || velocity_y_q16_16_per_s == NULL ||
        velocity_x_q16_16_per_s == velocity_y_q16_16_per_s || elapsed == 0u) return false;
    if (!rate_q16(start_x_q16_16, current_x_q16_16, elapsed, &vx) ||
        !rate_q16(start_y_q16_16, current_y_q16_16, elapsed, &vy)) return false;
    *velocity_x_q16_16_per_s = vx;
    *velocity_y_q16_16_per_s = vy;
    return true;
}

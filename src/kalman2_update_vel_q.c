#include "quantiva/kalman2_update_vel_q.h"

#include <limits.h>
#include <stddef.h>

static int64_t round_div_65536_even(int64_t value)
{
    const bool negative = value < 0;
    const uint64_t magnitude = negative
        ? (uint64_t)(-(value + 1)) + UINT64_C(1)
        : (uint64_t)value;
    uint64_t quotient = magnitude >> 16;
    const uint64_t remainder = magnitude & UINT64_C(0xffff);
    if (remainder > UINT64_C(0x8000) ||
        (remainder == UINT64_C(0x8000) && (quotient & UINT64_C(1)) != 0)) {
        ++quotient;
    }
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

bool quantiva_kalman2_update_vel_q(int32_t velocity_pred_q16_16,
                             int32_t position_pred_q16_16,
                             int32_t position_meas_q16_16,
                             int32_t velocity_gain_q16_16,
                             int32_t *velocity_next_q16_16)
{
    if (velocity_next_q16_16 == NULL) {
        return false;
    }
    const int64_t innovation = (int64_t)position_meas_q16_16 -
                               (int64_t)position_pred_q16_16;
    const int64_t product = innovation * (int64_t)velocity_gain_q16_16;
    const int64_t correction = round_div_65536_even(product);
    const int64_t result = (int64_t)velocity_pred_q16_16 + correction;
    if (result < INT32_MIN || result > INT32_MAX) {
        return false;
    }
    *velocity_next_q16_16 = (int32_t)result;
    return true;
}

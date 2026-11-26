#include "quantiva/constant_accel_predict_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
static int64_t round_even_div(int64_t numerator, uint64_t denominator)
{
    const bool negative = numerator < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-numerator) : (uint64_t)numerator;
    uint64_t quotient = magnitude / denominator;
    const uint64_t remainder = magnitude % denominator;
    if (remainder > denominator / 2u ||
        (denominator % 2u == 0u && remainder == denominator / 2u && (quotient & 1u) != 0u)) ++quotient;
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}
bool quantiva_constant_accel_predict_q(int32_t position_q16_16,
                                 int32_t velocity_q16_16_per_s,
                                 int32_t acceleration_q16_16_per_s2,
                                 uint32_t dt_us,
                                 int32_t *predicted_q16_16)
{
    int64_t v_product, a_product, result;
    if (predicted_q16_16 == NULL || dt_us > 65535u) return false;
    v_product = (int64_t)velocity_q16_16_per_s * (int64_t)dt_us;
    a_product = (int64_t)acceleration_q16_16_per_s2 * (int64_t)dt_us * (int64_t)dt_us;
    result = (int64_t)position_q16_16 + round_even_div(v_product, UINT64_C(1000000)) +
             round_even_div(a_product, UINT64_C(2000000000000));
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *predicted_q16_16 = (int32_t)result;
    return true;
}

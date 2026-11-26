#include "quantiva/cpx_normalize_q.h"
#include <stddef.h>

#define Q30_ONE UINT64_C(1073741824)

static uint64_t abs_i32(int32_t value)
{
    return value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
}

static uint64_t sqrt_round_nearest(uint64_t value)
{
    uint64_t low = 0u, high = UINT64_C(2147483648);
    uint64_t root, delta;
    while (low + 1u < high) {
        uint64_t middle = low + (high - low) / 2u;
        if (middle * middle <= value) low = middle;
        else high = middle;
    }
    root = low;
    delta = value - root * root;
    if (delta > root) ++root;
    return root;
}

static uint64_t divide_round_even(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) ++quotient;
    return quotient;
}

bool quantiva_cpx_normalize_q(const quantiva_cpx_q *input, quantiva_cpx_q *output)
{
    int32_t real, imag;
    int64_t scaled_real, scaled_imag;
    quantiva_cpx_q result;
    uint64_t real_magnitude, imag_magnitude, maximum, squared, norm;
    uint64_t scaled_real_magnitude, scaled_imag_magnitude;
    int64_t rounded_real, rounded_imag;
    if (input == NULL || output == NULL) return false;
    real = input->real;
    imag = input->imag;
    real_magnitude = abs_i32(real);
    imag_magnitude = abs_i32(imag);
    maximum = real_magnitude > imag_magnitude ? real_magnitude : imag_magnitude;
    if (maximum == 0u) return false;
    scaled_real_magnitude = (real_magnitude * Q30_ONE) / maximum;
    scaled_imag_magnitude = (imag_magnitude * Q30_ONE) / maximum;
    scaled_real = real < 0 ? -(int64_t)scaled_real_magnitude : (int64_t)scaled_real_magnitude;
    scaled_imag = imag < 0 ? -(int64_t)scaled_imag_magnitude : (int64_t)scaled_imag_magnitude;
    squared = (uint64_t)(scaled_real * scaled_real) +
              (uint64_t)(scaled_imag * scaled_imag);
    norm = sqrt_round_nearest(squared);
    if (norm == 0u) return false;
    rounded_real = (int64_t)divide_round_even(scaled_real_magnitude * Q30_ONE, norm);
    rounded_imag = (int64_t)divide_round_even(scaled_imag_magnitude * Q30_ONE, norm);
    result.real = (int32_t)(real < 0 ? -rounded_real : rounded_real);
    result.imag = (int32_t)(imag < 0 ? -rounded_imag : rounded_imag);
    *output = result;
    return true;
}

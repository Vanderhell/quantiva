#include "quantiva/cpx_clamp_mag_q.h"
#include <stddef.h>

static uint64_t magnitude_i32(int32_t value)
{
    return value < 0 ? UINT64_C(0) - (uint64_t)(int64_t)value : (uint64_t)value;
}

static uint64_t sqrt_ceil_u64(uint64_t value)
{
    uint64_t low = 0u, high = UINT64_C(3037000500);
    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * middle < value) low = middle;
        else high = middle;
    }
    return high;
}

bool quantiva_cpx_clamp_mag_q(const quantiva_cpx_q *input, uint32_t max_magnitude,
                        quantiva_cpx_q *result)
{
    int32_t real, imag;
    uint64_t real_magnitude, imag_magnitude, squared, limit_squared, denominator;
    quantiva_cpx_q temporary;
    if (input == NULL || result == NULL) return false;
    real = input->real;
    imag = input->imag;
    real_magnitude = magnitude_i32(real);
    imag_magnitude = magnitude_i32(imag);
    squared = real_magnitude * real_magnitude + imag_magnitude * imag_magnitude;
    limit_squared = (uint64_t)max_magnitude * max_magnitude;
    if (squared <= limit_squared) {
        temporary = *input;
    } else {
        denominator = sqrt_ceil_u64(squared);
        real_magnitude = real_magnitude * max_magnitude / denominator;
        imag_magnitude = imag_magnitude * max_magnitude / denominator;
        temporary.real = real < 0 ? -(int32_t)real_magnitude : (int32_t)real_magnitude;
        temporary.imag = imag < 0 ? -(int32_t)imag_magnitude : (int32_t)imag_magnitude;
    }
    *result = temporary;
    return true;
}

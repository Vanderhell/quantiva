#include "quantiva/cpx_mag2_q.h"
#include <stddef.h>

static uint64_t round_shift_even_u64(uint64_t value, unsigned bits)
{
    uint64_t quotient;
    uint64_t remainder;
    uint64_t half;
    if (bits == 0u) return value;
    quotient = value >> bits;
    remainder = value & ((UINT64_C(1) << bits) - UINT64_C(1));
    half = UINT64_C(1) << (bits - 1u);
    if (remainder > half ||
        (remainder == half && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    return quotient;
}

bool quantiva_cpx_mag2_q(const quantiva_cpx_q *value, unsigned fractional_bits,
                   uint32_t *magnitude_squared_q)
{
    int64_t real = 0;
    int64_t imag = 0;
    uint64_t sum;
    uint64_t rounded;
    if (value == NULL || magnitude_squared_q == NULL || fractional_bits > 31u) return false;
    real = value->real;
    imag = value->imag;
    sum = (uint64_t)(real * real) + (uint64_t)(imag * imag);
    rounded = round_shift_even_u64(sum, fractional_bits);
    if (rounded > UINT32_MAX) return false;
    *magnitude_squared_q = (uint32_t)rounded;
    return true;
}

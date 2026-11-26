#include "quantiva/cpx_div_q.h"
#include <limits.h>
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? UINT64_C(0) - (uint64_t)value : (uint64_t)value;
}

static void signed_magnitude_sum(int64_t first, int64_t second, bool subtract_second,
                                 bool *negative, uint64_t *magnitude)
{
    const uint64_t first_magnitude = magnitude_i64(first);
    const uint64_t second_magnitude = magnitude_i64(second);
    const bool first_negative = first < 0;
    const bool second_negative = (second < 0) != subtract_second;
    if (first_magnitude == 0u) {
        *negative = second_negative;
        *magnitude = second_magnitude;
    } else if (second_magnitude == 0u) {
        *negative = first_negative;
        *magnitude = first_magnitude;
    } else if (first_negative == second_negative) {
        *negative = first_negative;
        *magnitude = first_magnitude + second_magnitude;
    } else if (first_magnitude >= second_magnitude) {
        *negative = first_negative;
        *magnitude = first_magnitude - second_magnitude;
    } else {
        *negative = second_negative;
        *magnitude = second_magnitude - first_magnitude;
    }
}

static bool divide_scaled_round_even(uint64_t numerator, uint64_t denominator,
                                     unsigned bits, bool negative, int32_t *output)
{
    const uint64_t limit = negative ? (UINT64_C(1) << 31u) : (uint64_t)INT32_MAX;
    uint64_t quotient, remainder;
    unsigned i;
    if (denominator == 0u) return false;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (quotient > limit) return false;
    for (i = 0u; i < bits; ++i) {
        uint64_t bit;
        if (remainder >= denominator - remainder) {
            remainder -= denominator - remainder;
            bit = 1u;
        } else {
            remainder += remainder;
            bit = 0u;
        }
        quotient = quotient * 2u + bit;
        if (quotient > limit) return false;
    }
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > limit) return false;
    if (negative) {
        *output = quotient == (UINT64_C(1) << 31u) ? INT32_MIN : -(int32_t)quotient;
    } else {
        *output = (int32_t)quotient;
    }
    return true;
}

bool quantiva_cpx_div_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result)
{
    int32_t ar, ai, br, bi;
    int64_t arbr, aibi, aibr, arbi;
    uint64_t denominator, real_magnitude, imag_magnitude;
    bool real_negative, imag_negative;
    quantiva_cpx_q temporary;
    if (a == NULL || b == NULL || result == NULL || fractional_bits > 31u) return false;
    ar = a->real; ai = a->imag;
    br = b->real; bi = b->imag;
    denominator = (uint64_t)((int64_t)br * br) + (uint64_t)((int64_t)bi * bi);
    if (denominator == 0u) return false;
    arbr = (int64_t)ar * br;
    aibi = (int64_t)ai * bi;
    aibr = (int64_t)ai * br;
    arbi = (int64_t)ar * bi;
    signed_magnitude_sum(arbr, aibi, false, &real_negative, &real_magnitude);
    signed_magnitude_sum(aibr, arbi, true, &imag_negative, &imag_magnitude);
    if (!divide_scaled_round_even(real_magnitude, denominator, fractional_bits,
                                  real_negative, &temporary.real) ||
        !divide_scaled_round_even(imag_magnitude, denominator, fractional_bits,
                                  imag_negative, &temporary.imag)) return false;
    *result = temporary;
    return true;
}

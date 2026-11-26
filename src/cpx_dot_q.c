#include "quantiva/cpx_dot_q.h"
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

static bool round_component(bool negative, uint64_t magnitude, unsigned bits, int32_t *out)
{
    uint64_t quotient = magnitude >> bits;
    uint64_t remainder;
    uint64_t half;
    if (bits == 0u) {
        remainder = 0u;
        half = 0u;
    } else {
        remainder = magnitude & ((UINT64_C(1) << bits) - 1u);
        half = UINT64_C(1) << (bits - 1u);
        if (remainder > half ||
            (remainder == half && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    }
    if (negative) {
        if (quotient > (UINT64_C(1) << 31u)) return false;
        *out = quotient == (UINT64_C(1) << 31u) ? INT32_MIN : -(int32_t)quotient;
    } else {
        if (quotient > (uint64_t)INT32_MAX) return false;
        *out = (int32_t)quotient;
    }
    return true;
}

bool quantiva_cpx_dot_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result)
{
    int32_t ar, ai, br, bi;
    int64_t arbr, aibi, arbi, aibr;
    bool real_negative, imag_negative;
    uint64_t real_magnitude, imag_magnitude;
    quantiva_cpx_q temporary;
    if (a == NULL || b == NULL || result == NULL || fractional_bits > 31u) return false;
    ar = a->real; ai = a->imag;
    br = b->real; bi = b->imag;
    arbr = (int64_t)ar * br;
    aibi = (int64_t)ai * bi;
    arbi = (int64_t)ar * bi;
    aibr = (int64_t)ai * br;
    signed_magnitude_sum(arbr, aibi, false, &real_negative, &real_magnitude);
    signed_magnitude_sum(arbi, aibr, true, &imag_negative, &imag_magnitude);
    if (!round_component(real_negative, real_magnitude, fractional_bits, &temporary.real) ||
        !round_component(imag_negative, imag_magnitude, fractional_bits, &temporary.imag)) return false;
    *result = temporary;
    return true;
}

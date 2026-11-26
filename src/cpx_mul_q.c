#include "quantiva/cpx_mul_q.h"
#include <limits.h>
#include <stddef.h>

static bool checked_sum_i64(int64_t a, int64_t b, int64_t *sum)
{
    if ((b > 0 && a > INT64_MAX - b) ||
        (b < 0 && a < INT64_MIN - b)) return false;
    *sum = a + b;
    return true;
}

static bool checked_difference_i64(int64_t a, int64_t b, int64_t *difference)
{
    if ((b < 0 && a > INT64_MAX + b) ||
        (b > 0 && a < INT64_MIN + b)) return false;
    *difference = a - b;
    return true;
}

static int64_t round_shift_even_i64(int64_t value, unsigned bits)
{
    uint64_t magnitude = value < 0 ? UINT64_C(0) - (uint64_t)value
                                   : (uint64_t)value;
    uint64_t quotient;
    uint64_t remainder;
    uint64_t half;
    if (bits == 0u) return value;
    quotient = magnitude >> bits;
    remainder = magnitude & ((UINT64_C(1) << bits) - UINT64_C(1));
    half = UINT64_C(1) << (bits - 1u);
    if (remainder > half ||
        (remainder == half && (quotient & UINT64_C(1)) != 0u)) ++quotient;
    return value < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

bool quantiva_cpx_mul_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result)
{
    int64_t ar, ai, br, bi;
    int64_t arbr, aibi, arbi, aibr;
    int64_t real_numerator, imag_numerator;
    int64_t real_rounded, imag_rounded;
    quantiva_cpx_q temporary;

    if (a == NULL || b == NULL || result == NULL || fractional_bits > 31u) return false;
    ar = a->real; ai = a->imag;
    br = b->real; bi = b->imag;
    arbr = ar * br;
    aibi = ai * bi;
    arbi = ar * bi;
    aibr = ai * br;
    if (!checked_difference_i64(arbr, aibi, &real_numerator) ||
        !checked_sum_i64(arbi, aibr, &imag_numerator)) return false;
    real_rounded = round_shift_even_i64(real_numerator, fractional_bits);
    imag_rounded = round_shift_even_i64(imag_numerator, fractional_bits);
    if (real_rounded < INT32_MIN || real_rounded > INT32_MAX ||
        imag_rounded < INT32_MIN || imag_rounded > INT32_MAX) return false;
    temporary.real = (int32_t)real_rounded;
    temporary.imag = (int32_t)imag_rounded;
    *result = temporary;
    return true;
}

#ifndef QUANTIVA_INTERNAL_Q_ARITHMETIC_SUPPORT_H
#define QUANTIVA_INTERNAL_Q_ARITHMETIC_SUPPORT_H

#include <stdbool.h>
#include <stdint.h>
#include <limits.h>

/* Private fixed-point support shared by Quantiva operations. */
static inline bool quantiva_internal_q_div_round_even(
    int32_t a, int32_t b, unsigned fractional_bits, int32_t *quotient)
{
    int64_t numerator, result;
    uint64_t magnitude, denominator, q, remainder;
    bool negative;

    if (quotient == 0 || b == 0 || fractional_bits > 31u) return false;
    numerator = (int64_t)a * (INT64_C(1) << fractional_bits);
    negative = (numerator < 0) != (b < 0);
    magnitude = numerator < 0 ? (uint64_t)(-numerator)
                              : (uint64_t)numerator;
    denominator = b < 0 ? (uint64_t)(-(int64_t)b) : (uint64_t)b;
    q = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (q & 1u) != 0u)) {
        ++q;
    }
    result = negative ? -(int64_t)q : (int64_t)q;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *quotient = (int32_t)result;
    return true;
}

static inline bool quantiva_internal_q_mul_round_even(
    int32_t a, int32_t b, unsigned fractional_bits, int32_t *product)
{
    int64_t wide_product, result;
    uint64_t magnitude, denominator, quotient, remainder;

    if (product == 0 || fractional_bits > 31u) return false;
    wide_product = (int64_t)a * b;
    magnitude = wide_product < 0 ? (uint64_t)(-wide_product)
                                 : (uint64_t)wide_product;
    denominator = UINT64_C(1) << fractional_bits;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    result = wide_product < 0 ? -(int64_t)quotient : (int64_t)quotient;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *product = (int32_t)result;
    return true;
}

static inline bool quantiva_internal_q_to_i32_round(
    int32_t raw, unsigned fractional_bits, int32_t *integer)
{
    uint64_t magnitude, quotient, remainder, denominator;
    int64_t result;

    if (integer == 0 || fractional_bits > 31u) return false;
    magnitude = raw < 0 ? (uint64_t)(-(int64_t)raw) : (uint64_t)raw;
    denominator = UINT64_C(1) << fractional_bits;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    result = raw < 0 ? -(int64_t)quotient : (int64_t)quotient;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *integer = (int32_t)result;
    return true;
}

#endif

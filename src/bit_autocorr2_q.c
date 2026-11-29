#include "quantiva/bit_autocorr2_q.h"
#include "internal/bitset_count_ones_u32.h"
#include <stddef.h>

bool quantiva_bit_autocorr2_q(uint32_t word, int32_t *autocorrelation_q16)
{
    const int64_t sample_count = INT64_C(32);
    const uint32_t ones = quantiva_internal_bitset_count_ones_u32(word);
    const uint32_t lag_pairs = quantiva_internal_bitset_count_ones_u32(
        (word & (word >> 2u)) & UINT32_C(0x3fffffff));
    const uint32_t endpoints = (word & UINT32_C(1)) +
                               ((word >> 1u) & UINT32_C(1)) +
                               ((word >> 30u) & UINT32_C(1)) +
                               ((word >> 31u) & UINT32_C(1));
    int64_t numerator;
    int64_t denominator;
    int64_t scaled_numerator;
    int64_t quotient;
    int64_t remainder;
    uint64_t remainder_magnitude;

    if (autocorrelation_q16 == NULL || ones == 0u || ones == 32u) {
        return false;
    }

    numerator = sample_count * sample_count * (int64_t)lag_pairs -
                sample_count * (int64_t)ones *
                    (INT64_C(2) * (int64_t)ones - (int64_t)endpoints) +
                INT64_C(30) * (int64_t)ones * (int64_t)ones;
    denominator = sample_count * (int64_t)ones *
                  (sample_count - (int64_t)ones);
    scaled_numerator = numerator * INT64_C(65536);
    quotient = scaled_numerator / denominator;
    remainder = scaled_numerator % denominator;
    remainder_magnitude = remainder < 0 ?
        (uint64_t)(-remainder) : (uint64_t)remainder;

    if (remainder_magnitude * UINT64_C(2) > (uint64_t)denominator ||
        (remainder_magnitude * UINT64_C(2) == (uint64_t)denominator &&
         quotient % INT64_C(2) != 0)) {
        quotient += scaled_numerator < 0 ? -1 : 1;
    }

    if (quotient < INT32_MIN || quotient > INT32_MAX) {
        return false;
    }

    *autocorrelation_q16 = (int32_t)quotient;
    return true;
}

#include "quantiva/cpx_recip_q.h"
#include <limits.h>
#include <stddef.h>

static bool divide_scaled_round_even(uint64_t numerator, uint64_t denominator,
                                     unsigned bits, bool negative, int32_t *output)
{
    const uint64_t limit = negative ? (UINT64_C(1) << 31u) : (uint64_t)INT32_MAX;
    uint64_t quotient, remainder;
    unsigned i;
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

bool quantiva_cpx_recip_q(const quantiva_cpx_q *input, unsigned fractional_bits,
                    quantiva_cpx_q *result)
{
    int32_t real, imag;
    uint64_t real_magnitude, imag_magnitude, denominator;
    quantiva_cpx_q temporary;
    if (input == NULL || result == NULL || fractional_bits > 31u) return false;
    real = input->real;
    imag = input->imag;
    denominator = (uint64_t)((int64_t)real * real) +
                  (uint64_t)((int64_t)imag * imag);
    if (denominator == 0u) return false;
    real_magnitude = real < 0 ? UINT64_C(0) - (uint64_t)(int64_t)real
                              : (uint64_t)real;
    imag_magnitude = imag < 0 ? UINT64_C(0) - (uint64_t)(int64_t)imag
                              : (uint64_t)imag;
    /* This pre-scale remains <= 2^62; the helper supplies the other factor 2^f. */
    if (!divide_scaled_round_even(real_magnitude << fractional_bits, denominator,
                                  fractional_bits,
                                  real < 0, &temporary.real) ||
        !divide_scaled_round_even(imag_magnitude << fractional_bits, denominator,
                                  fractional_bits,
                                  imag >= 0, &temporary.imag)) return false;
    *result = temporary;
    return true;
}

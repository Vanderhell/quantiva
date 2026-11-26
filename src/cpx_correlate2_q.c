#include "quantiva/cpx_correlate2_q.h"
#include <limits.h>
#include <stddef.h>

typedef struct {
    uint64_t low;
    unsigned high;
} u65;

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? UINT64_C(0) - (uint64_t)value : (uint64_t)value;
}

static void add_u65(u65 *value, uint64_t addend)
{
    uint64_t previous = value->low;
    value->low += addend;
    if (value->low < previous) ++value->high;
}

static int compare_u65(u65 a, u65 b)
{
    if (a.high != b.high) return a.high > b.high ? 1 : -1;
    if (a.low != b.low) return a.low > b.low ? 1 : -1;
    return 0;
}

static u65 subtract_u65(u65 a, u65 b)
{
    u65 result;
    unsigned borrow = a.low < b.low ? 1u : 0u;
    result.low = a.low - b.low;
    result.high = a.high - b.high - borrow;
    return result;
}

static void add_product(u65 *positive, u65 *negative,
                        int32_t a, int32_t b, bool subtract)
{
    int64_t product = (int64_t)a * b;
    bool is_negative = (product < 0) != subtract;
    add_u65(is_negative ? negative : positive, magnitude_i64(product));
}

static bool rounded_component(u65 positive, u65 negative, unsigned bits,
                              int32_t *result)
{
    int comparison = compare_u65(positive, negative);
    bool is_negative = comparison < 0;
    u65 magnitude = comparison < 0 ? subtract_u65(negative, positive)
                                   : subtract_u65(positive, negative);
    uint64_t quotient, remainder = 0u;
    if (bits == 0u) {
        if (magnitude.high != 0u) return false;
        quotient = magnitude.low;
    } else {
        quotient = ((uint64_t)magnitude.high << (64u - bits)) |
                   (magnitude.low >> bits);
        remainder = magnitude.low & ((UINT64_C(1) << bits) - 1u);
        if (remainder > (UINT64_C(1) << (bits - 1u)) ||
            (remainder == (UINT64_C(1) << (bits - 1u)) &&
             (quotient & UINT64_C(1)) != 0u)) {
            if (quotient == UINT64_MAX) return false;
            ++quotient;
        }
    }
    if (is_negative) {
        if (quotient > (UINT64_C(1) << 31u)) return false;
        *result = quotient == (UINT64_C(1) << 31u) ? INT32_MIN
                                                    : -(int32_t)quotient;
    } else {
        if (quotient > (uint64_t)INT32_MAX) return false;
        *result = (int32_t)quotient;
    }
    return true;
}

static bool accumulate_component(const quantiva_cpx_q a[2], const quantiva_cpx_q b[2],
                                 bool imaginary, unsigned bits, int32_t *result)
{
    u65 positive = {0u, 0u}, negative = {0u, 0u};
    unsigned i;
    for (i = 0u; i < 2u; ++i) {
        if (imaginary) {
            add_product(&positive, &negative, a[i].imag, b[i].real, false);
            add_product(&positive, &negative, a[i].real, b[i].imag, true);
        } else {
            add_product(&positive, &negative, a[i].real, b[i].real, false);
            add_product(&positive, &negative, a[i].imag, b[i].imag, false);
        }
    }
    return rounded_component(positive, negative, bits, result);
}

bool quantiva_cpx_correlate2_q(const quantiva_cpx_q a[2], const quantiva_cpx_q b[2],
                         unsigned fractional_bits, quantiva_cpx_q *result)
{
    quantiva_cpx_q temporary;
    if (a == NULL || b == NULL || result == NULL || fractional_bits > 31u) return false;
    if (!accumulate_component(a, b, false, fractional_bits, &temporary.real) ||
        !accumulate_component(a, b, true, fractional_bits, &temporary.imag)) return false;
    *result = temporary;
    return true;
}

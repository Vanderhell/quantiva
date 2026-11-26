#include "quantiva/cpx_power_q.h"
#include "quantiva/cpx_mul_q.h"
#include <stddef.h>

bool quantiva_cpx_power_q(const quantiva_cpx_q *base, uint32_t exponent,
                    unsigned fractional_bits, quantiva_cpx_q *result)
{
    quantiva_cpx_q accumulator, factor, temporary;
    if (base == NULL || result == NULL || fractional_bits > 31u) return false;
    if (exponent == 0u) {
        if (fractional_bits == 31u) return false;
        accumulator = (quantiva_cpx_q){(int32_t)(UINT32_C(1) << fractional_bits), 0};
        *result = accumulator;
        return true;
    }
    accumulator = *base;
    factor = *base;
    exponent -= 1u;
    while (exponent != 0u) {
        if ((exponent & 1u) != 0u) {
            if (!quantiva_cpx_mul_q(&accumulator, &factor, fractional_bits, &temporary)) return false;
            accumulator = temporary;
        }
        exponent >>= 1u;
        if (exponent != 0u) {
            if (!quantiva_cpx_mul_q(&factor, &factor, fractional_bits, &temporary)) return false;
            factor = temporary;
        }
    }
    *result = accumulator;
    return true;
}

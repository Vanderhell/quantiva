#include <stdbool.h>
#include <stdint.h>
#include "../../src/internal/q_arithmetic_support.h"

/* Test-only bridge for the preserved archived oracle's former public call. */
bool quantiva_q_mul_round_even(int32_t a, int32_t b, unsigned fractional_bits,
                               int32_t *product)
{
    return quantiva_internal_q_mul_round_even(a, b, fractional_bits, product);
}

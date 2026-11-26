#include "quantiva/cpx_div_q.h"
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

__extension__ typedef __int128 int128_t;
__extension__ typedef unsigned __int128 uint128_t;

static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13u; x ^= x >> 17u; x ^= x << 5u;
    *state = x;
    return x;
}

static int32_t next_i32(uint32_t *state)
{
    uint32_t raw = next_random(state);
    int64_t wide = raw <= (uint32_t)INT32_MAX ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)wide;
}

static int expected_component(int128_t numerator, uint64_t denominator,
                              unsigned bits, int32_t *output)
{
    const int negative = numerator < 0;
    uint128_t magnitude = negative ? (uint128_t)(-numerator) : (uint128_t)numerator;
    uint128_t scaled = magnitude << bits;
    uint128_t quotient = scaled / denominator;
    const uint128_t remainder = scaled % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) ++quotient;
    if (negative) {
        if (quotient > ((uint128_t)1u << 31u)) return 0;
        *output = quotient == ((uint128_t)1u << 31u) ? INT32_MIN : -(int32_t)quotient;
    } else {
        if (quotient > INT32_MAX) return 0;
        *output = (int32_t)quotient;
    }
    return 1;
}

static int check(quantiva_cpx_q a, quantiva_cpx_q b, unsigned bits)
{
    quantiva_cpx_q output = {71, 93};
    const quantiva_cpx_q sentinel = output;
    const uint64_t denominator = (uint64_t)((int64_t)b.real * b.real) +
                                 (uint64_t)((int64_t)b.imag * b.imag);
    int32_t expected_real, expected_imag;
    int expected_ok;
    int ok;
    if (denominator == 0u) expected_ok = 0;
    else expected_ok = expected_component((int128_t)a.real*b.real + (int128_t)a.imag*b.imag,
                                          denominator, bits, &expected_real) &&
                       expected_component((int128_t)a.imag*b.real - (int128_t)a.real*b.imag,
                                          denominator, bits, &expected_imag);
    ok = quantiva_cpx_div_q(&a, &b, bits, &output);
    if (ok != expected_ok) return 1;
    if (ok && (output.real != expected_real || output.imag != expected_imag)) return 2;
    if (!ok && (output.real != sentinel.real || output.imag != sentinel.imag)) return 3;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    static const unsigned scales[] = {0u, 1u, 16u, 31u};
    uint32_t a, b, c, d, n, state = UINT32_C(0x3292c0de);
    for (a = 0u; a < 7u; ++a)
        for (b = 0u; b < 7u; ++b)
            for (c = 0u; c < 7u; ++c)
                for (d = 0u; d < 7u; ++d)
                    for (n = 0u; n < 4u; ++n) {
                        quantiva_cpx_q x = {edge[a], edge[b]}, y = {edge[c], edge[d]};
                        int result = check(x, y, scales[n]);
                        if (result) return 10 + result;
                    }
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        quantiva_cpx_q x = {next_i32(&state), next_i32(&state)};
        quantiva_cpx_q y = {next_i32(&state), next_i32(&state)};
        int result = check(x, y, next_random(&state) % 32u);
        if (result) return 20 + result;
    }
    {
        quantiva_cpx_q numerator = {INT32_MIN, INT32_MAX};
        quantiva_cpx_q denominator = {0, 0}, output = {71, 93};
        if (quantiva_cpx_div_q(&numerator, &denominator, 31u, &output) ||
            output.real != 71 || output.imag != 93) return 30;
        denominator = (quantiva_cpx_q){INT32_MIN, INT32_MIN};
        if (!quantiva_cpx_div_q(&denominator, &denominator, 30u, &output) ||
            output.real != (INT32_C(1) << 30) || output.imag != 0) return 31;
        if (quantiva_cpx_div_q(NULL, &denominator, 30u, &output) || output.real != (INT32_C(1) << 30)) return 32;
        if (quantiva_cpx_div_q(&numerator, &denominator, 32u, &output)) return 33;
        if (quantiva_cpx_div_q(&numerator, &denominator, 30u, NULL)) return 34;
        numerator = (quantiva_cpx_q){3, 1};
        denominator = (quantiva_cpx_q){4, 0};
        if (!quantiva_cpx_div_q(&numerator, &denominator, 1u, &output) ||
            output.real != 2 || output.imag != 0) return 35;
        numerator = (quantiva_cpx_q){-3, -1};
        if (!quantiva_cpx_div_q(&numerator, &denominator, 1u, &output) ||
            output.real != -2 || output.imag != 0) return 36;
        numerator = (quantiva_cpx_q){1, 0};
        denominator = (quantiva_cpx_q){2, 0};
        if (!quantiva_cpx_div_q(&numerator, &denominator, 1u, &denominator) ||
            denominator.real != 1 || denominator.imag != 0) return 37;
        numerator = (quantiva_cpx_q){0, INT32_MIN};
        denominator = (quantiva_cpx_q){1, 0};
        output = (quantiva_cpx_q){71, 93};
        if (quantiva_cpx_div_q(&numerator, &denominator, 31u, &output) ||
            output.real != 71 || output.imag != 93) return 38;
    }
    return 0;
}

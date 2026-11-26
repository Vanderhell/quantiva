#include "quantiva/cpx_dot_q.h"
#include "quantiva/cpx_conj_q.h"
#include "quantiva/cpx_mul_q.h"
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

static int expected_component(int128_t value, unsigned bits, int32_t *output)
{
    const int negative = value < 0;
    uint128_t magnitude = negative ? (uint128_t)(-value) : (uint128_t)value;
    uint128_t quotient = magnitude >> bits;
    if (bits != 0u) {
        const uint128_t remainder = magnitude & (((uint128_t)1u << bits) - 1u);
        const uint128_t half = (uint128_t)1u << (bits - 1u);
        if (remainder > half || (remainder == half && (quotient & 1u) != 0u)) ++quotient;
    }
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
    const int128_t real = (int128_t)a.real * b.real + (int128_t)a.imag * b.imag;
    const int128_t imag = (int128_t)a.real * b.imag - (int128_t)a.imag * b.real;
    int32_t expected_real = 0, expected_imag = 0;
    const int expected_ok = expected_component(real, bits, &expected_real) &&
                            expected_component(imag, bits, &expected_imag);
    const int ok = quantiva_cpx_dot_q(&a, &b, bits, &output);
    if (ok != expected_ok) return 1;
    if (ok && (output.real != expected_real || output.imag != expected_imag)) return 2;
    if (!ok && (output.real != sentinel.real || output.imag != sentinel.imag)) return 3;

    {
        quantiva_cpx_q conjugated, composed = sentinel;
        const int conjugate_ok = quantiva_cpx_conj_q(&a, &conjugated);
        if (conjugate_ok) {
            const int composed_ok = quantiva_cpx_mul_q(&conjugated, &b, bits, &composed);
            if (composed_ok != expected_ok) return 4;
            if (composed_ok && (composed.real != expected_real || composed.imag != expected_imag)) return 5;
        }
    }
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    static const unsigned scales[] = {0u, 1u, 16u, 31u};
    uint32_t a, b, c, d, n, state = UINT32_C(0x3291c0de);
    if (check((quantiva_cpx_q){1, 1}, (quantiva_cpx_q){1, 2}, 1u) != 0) return 9;
    if (check((quantiva_cpx_q){-1, -1}, (quantiva_cpx_q){1, 2}, 1u) != 0) return 8;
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
        quantiva_cpx_q a0 = {0, INT32_MIN}, b0 = {0, 1}, out = {17, 29};
        if (quantiva_cpx_conj_q(&a0, &out)) return 30;
        if (!quantiva_cpx_dot_q(&a0, &b0, 31u, &out) || out.real != -1 || out.imag != 0) return 31;
        if (!quantiva_cpx_dot_q(&a0, &b0, 31u, &a0) || a0.real != -1 || a0.imag != 0) return 32;
        out = (quantiva_cpx_q){17, 29};
        if (quantiva_cpx_dot_q(NULL, &b0, 31u, &out) || out.real != 17 || out.imag != 29) return 33;
        if (quantiva_cpx_dot_q(&a0, &b0, 32u, &out) || out.real != 17 || out.imag != 29) return 34;
        if (quantiva_cpx_dot_q(&a0, &b0, 31u, NULL)) return 35;
    }
    {
        quantiva_cpx_q a0 = {INT32_MAX, INT32_MIN};
        quantiva_cpx_q b0 = {-1, INT32_MIN};
        quantiva_cpx_q out = {17, 29}, product;
        if (quantiva_cpx_conj_q(&a0, &product) || quantiva_cpx_conj_q(&b0, &product)) return 36;
        if (quantiva_cpx_mul_q(&a0, &b0, 31u, &product)) return 37;
        if (!quantiva_cpx_dot_q(&a0, &b0, 31u, &out) ||
            out.real != INT32_MAX || out.imag != INT32_MIN) return 38;
    }
    return 0;
}

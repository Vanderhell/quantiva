#include <stddef.h>
#include "quantiva/cpx_power_q.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 int128_t;
__extension__ typedef unsigned __int128 uint128_t;
#else
#error "This differential test requires a compiler with 128-bit integer support"
#endif

static int64_t round_even(int128_t n, unsigned bits)
{
    uint128_t m = n < 0 ? (uint128_t)(-n) : (uint128_t)n;
    uint128_t q;
    uint128_t r;
    uint128_t half;
    if (bits == 0u) return (int64_t)n;
    q = m >> bits;
    r = m & (((uint128_t)1 << bits) - 1u);
    half = (uint128_t)1 << (bits - 1u);
    if (r > half || (r == half && (q & 1u) != 0u)) ++q;
    return n < 0 ? -(int64_t)q : (int64_t)q;
}

static int mul_ref(quantiva_cpx_q a, quantiva_cpx_q b, unsigned bits, quantiva_cpx_q *out)
{
    int128_t re = (int128_t)a.real * b.real - (int128_t)a.imag * b.imag;
    int128_t im = (int128_t)a.real * b.imag + (int128_t)a.imag * b.real;
    int64_t rr = round_even(re, bits), ii = round_even(im, bits);
    if (rr < INT32_MIN || rr > INT32_MAX || ii < INT32_MIN || ii > INT32_MAX)
        return 0;
    out->real = (int32_t)rr; out->imag = (int32_t)ii;
    return 1;
}

static int power_ref(quantiva_cpx_q base, uint32_t exponent, unsigned bits,
                     quantiva_cpx_q *out)
{
    quantiva_cpx_q acc, factor, tmp;
    if (exponent == 0u) {
        if (bits == 31u) return 0;
        out->real = (int32_t)(UINT32_C(1) << bits); out->imag = 0;
        return 1;
    }
    acc = base; factor = base; --exponent;
    while (exponent != 0u) {
        if ((exponent & 1u) != 0u) {
            if (!mul_ref(acc, factor, bits, &tmp)) return 0;
            acc = tmp;
        }
        exponent >>= 1u;
        if (exponent != 0u) {
            if (!mul_ref(factor, factor, bits, &tmp)) return 0;
            factor = tmp;
        }
    }
    *out = acc;
    return 1;
}

static uint32_t rng_state = UINT32_C(0x3299c0de);
static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5; return rng_state;
}

static int check(quantiva_cpx_q base, uint32_t exp, unsigned bits)
{
    quantiva_cpx_q actual = {123, -456}, expected = {123, -456};
    int want = power_ref(base, exp, bits, &expected);
    int got = quantiva_cpx_power_q(&base, exp, bits, &actual);
    if (got != want || (got && (actual.real != expected.real || actual.imag != expected.imag)) ||
        (!got && (actual.real != 123 || actual.imag != -456))) {
        fprintf(stderr, "mismatch base=(%d,%d) exp=%u f=%u got=%d want=%d\n",
                base.real, base.imag, exp, bits, got, want);
        return 0;
    }
    return 1;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1,
                                   INT32_MAX - 1, INT32_MAX};
    static const uint32_t exps[] = {0u, 1u, 2u, 3u, 7u, 31u, UINT32_MAX};
    unsigned i, j, f, e;
    uint32_t n;
    quantiva_cpx_q z, out;
    for (i = 0; i < sizeof edge / sizeof edge[0]; ++i)
        for (j = 0; j < sizeof edge / sizeof edge[0]; ++j)
            for (f = 0; f <= 31u; ++f)
                for (e = 0; e < sizeof exps / sizeof exps[0]; ++e)
                    if (!check((quantiva_cpx_q){edge[i], edge[j]}, exps[e], f)) return 1;
    for (n = 0; n < 1000000u; ++n) {
        z.real = (int32_t)next_u32(); z.imag = (int32_t)next_u32();
        if (!check(z, next_u32(), next_u32() & 31u)) return 1;
    }
    z = (quantiva_cpx_q){0, 0};
    if (quantiva_cpx_power_q(NULL, 1u, 8u, &out) ||
        quantiva_cpx_power_q(&z, 1u, 32u, &out) ||
        quantiva_cpx_power_q(&z, 1u, 8u, NULL)) return 1;
    puts("PASS edge=10878 differential=1000000 invalid=3 transactional=checked");
    return 0;
}

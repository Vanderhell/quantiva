#include "../include/pc_cpx_correlate2_q.h"
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static __int128 round_even(__int128 n, unsigned bits)
{
    __uint128_t m = n < 0 ? (__uint128_t)(-n) : (__uint128_t)n;
    __uint128_t q, r, half;
    if (bits == 0u) return n;
    q = m >> bits; r = m & (((__uint128_t)1 << bits) - 1u);
    half = (__uint128_t)1 << (bits - 1u);
    if (r > half || (r == half && (q & 1u) != 0u)) ++q;
    return n < 0 ? -(__int128)q : (__int128)q;
}

static int check(const pc_cpx_q a[2], const pc_cpx_q b[2], unsigned bits)
{
    const pc_cpx_q sentinel = {71, -93};
    pc_cpx_q actual = sentinel;
    __int128 re = 0, im = 0;
    __int128 rr, ii;
    unsigned k;
    for (k = 0; k < 2u; ++k) {
        re += (__int128)a[k].real * b[k].real + (__int128)a[k].imag * b[k].imag;
        im += (__int128)a[k].imag * b[k].real - (__int128)a[k].real * b[k].imag;
    }
    rr = round_even(re, bits); ii = round_even(im, bits);
    {
        int want = rr >= INT32_MIN && rr <= INT32_MAX && ii >= INT32_MIN && ii <= INT32_MAX;
        int got = pc_cpx_correlate2_q(a, b, bits, &actual);
        return got == want && (got ? actual.real == rr && actual.imag == ii
                                  : actual.real == sentinel.real && actual.imag == sentinel.imag);
    }
}

static uint32_t state = UINT32_C(0x3304cafe);
static uint32_t next_u32(void)
{
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return state;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1,
                                   INT32_MAX - 1, INT32_MAX};
    pc_cpx_q a[2], b[2];
    unsigned i, j, k, l, bits;
    uint32_t n;
    for (i = 0; i < 7u; ++i)
        for (j = 0; j < 7u; ++j)
            for (k = 0; k < 7u; ++k)
                for (l = 0; l < 7u; ++l)
                    for (bits = 0; bits <= 31u; ++bits) {
                        a[0] = (pc_cpx_q){edge[i], edge[j]};
                        b[0] = (pc_cpx_q){edge[k], edge[l]};
                        a[1] = (pc_cpx_q){0, 0}; b[1] = (pc_cpx_q){0, 0};
                        if (!check(a, b, bits)) return 1;
                    }
    for (n = 0; n < 1000000u; ++n) {
        for (i = 0; i < 2u; ++i) {
            a[i] = (pc_cpx_q){(int32_t)next_u32(), (int32_t)next_u32()};
            b[i] = (pc_cpx_q){(int32_t)next_u32(), (int32_t)next_u32()};
        }
        if (!check(a, b, next_u32() & 31u)) {
            fprintf(stderr, "mismatch at seeded case %u\n", n); return 1;
        }
    }
    puts("PASS exact two-term differential edge=76832 seeded=1000000");
    return 0;
}

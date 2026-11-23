#include <stddef.h>
#include "../include/pc_cpx_normalize_q.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13u; x ^= x >> 17u; x ^= x << 5u;
    *state = x;
    return x;
}

static int64_t round_even(long double value)
{
    long double magnitude = fabsl(value);
    int64_t q = (int64_t)floorl(magnitude);
    long double remainder = magnitude - (long double)q;
    if (remainder > 0.5L || (remainder == 0.5L && (q & 1) != 0)) ++q;
    return value < 0.0L ? -q : q;
}

static int check(int32_t real, int32_t imag, uint32_t *max_error)
{
    pc_cpx_q complex = { real, imag };
    pc_cpx_q result = { 77, 88 };
    uint64_t squared = (uint64_t)((int64_t)real * real) +
                       (uint64_t)((int64_t)imag * imag);
    unsigned k;
    if (squared == 0u) {
        return !pc_cpx_normalize_q(&complex, &result) &&
               result.real == 77 && result.imag == 88 ? 0 : 1;
    }
    if (!pc_cpx_normalize_q(&complex, &result)) return 2;
    {
        long double norm = sqrtl((long double)squared);
        const int64_t expected[2] = {
            round_even((long double)real * 1073741824.0L / norm),
            round_even((long double)imag * 1073741824.0L / norm)
        };
        const int32_t actual[2] = { result.real, result.imag };
        for (k = 0u; k < 2u; ++k) {
            uint64_t error = actual[k] >= expected[k]
                ? (uint64_t)((int64_t)actual[k] - expected[k])
                : (uint64_t)(expected[k] - (int64_t)actual[k]);
            if (error > *max_error) *max_error = (uint32_t)error;
            if (error > 4u) return 3;
        }
    }
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    uint32_t a, b, n, state = UINT32_C(0x3289c0de), max_error = 0u;
    for (a = 0u; a < 7u; ++a) {
        for (b = 0u; b < 7u; ++b) {
            int rc = check(edge[a], edge[b], &max_error);
            if (rc != 0) return 10 + rc;
        }
    }
    for (n = 0u; n < UINT32_C(100000); ++n) {
        int32_t real = (int32_t)next_random(&state);
        int32_t imag = (int32_t)next_random(&state);
        int rc = check(real, imag, &max_error);
        if (rc != 0) return 20 + rc;
    }
    {
        pc_cpx_q alias = { INT32_MIN, INT32_MAX };
        pc_cpx_q before;
        if (!pc_cpx_normalize_q(&alias, &alias)) return 30;
        before = alias;
        if (pc_cpx_normalize_q(NULL, &alias) || alias.real != before.real ||
            alias.imag != before.imag) return 31;
        if (!pc_cpx_normalize_q(&alias, &alias)) return 32;
        if (pc_cpx_normalize_q(&alias, NULL)) return 33;
    }
    printf("PASS: 100049 independent inputs; maximum component error %lu Q1.30 codes\n",
           (unsigned long)max_error);
    return 0;
}

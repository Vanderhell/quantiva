#include "roundmath/quat_normalize_q.h"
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

static int32_t next_i32(uint32_t *state)
{
    uint32_t raw = next_random(state);
    int64_t wide = raw <= INT32_MAX ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)wide;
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
    int32_t input[4] = {real, imag, 0, 0};
    int32_t output[4] = {77, 88, 99, 111};
    pc_cpx_q complex = {real, imag}, direct = {77, 88};
    const uint64_t squared = (uint64_t)((int64_t)real * real) +
                             (uint64_t)((int64_t)imag * imag);
    unsigned k;
    if (squared == 0) {
        if (pc_quat_normalize_q(input, output)) return 1;
        if (output[0] != 77 || output[1] != 88 || output[2] != 99 || output[3] != 111) return 2;
        if (pc_cpx_normalize_q(&complex, &direct) || direct.real != 77 || direct.imag != 88) return 6;
        return 0;
    }
    if (!pc_quat_normalize_q(input, output)) return 3;
    if (!pc_cpx_normalize_q(&complex, &direct)) return 7;
    if (direct.real != output[0] || direct.imag != output[1]) return 8;
    if (output[2] != 0 || output[3] != 0) return 4;
    {
        const long double norm = sqrtl((long double)squared);
        const int64_t expected[2] = {
            round_even((long double)real * 1073741824.0L / norm),
            round_even((long double)imag * 1073741824.0L / norm)
        };
        for (k = 0u; k < 2u; ++k) {
            uint64_t error = output[k] >= expected[k]
                ? (uint64_t)((int64_t)output[k] - expected[k])
                : (uint64_t)(expected[k] - (int64_t)output[k]);
            if (error > *max_error) *max_error = (uint32_t)error;
            if (error > 4u) return 5;
        }
    }
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    uint32_t a, b, n, state = UINT32_C(0x3289c0de), max_error = 0u;
    for (a = 0u; a < 7u; ++a)
        for (b = 0u; b < 7u; ++b) {
            int result = check(edge[a], edge[b], &max_error);
            if (result) return 10 + result;
        }
    for (n = 0u; n < UINT32_C(100000); ++n) {
        int result = check(next_i32(&state), next_i32(&state), &max_error);
        if (result) return 20 + result;
    }
    {
        pc_cpx_q alias = {INT32_MIN, INT32_MAX};
        pc_cpx_q before;
        if (!pc_cpx_normalize_q(&alias, &alias)) return 30;
        before = alias;
        if (pc_cpx_normalize_q(NULL, &alias) || alias.real != before.real || alias.imag != before.imag) return 31;
        if (!pc_cpx_normalize_q(&alias, &alias)) return 32;
        if (pc_cpx_normalize_q(&alias, NULL)) return 33;
    }
    printf("PASS: 100049 inputs, max component error %lu Q1.30 codes\n", (unsigned long)max_error);
    return 0;
}

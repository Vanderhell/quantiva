#include <stddef.h>
#include <quantiva/cpx_rotate_q.h>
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
    long double mag = fabsl(value);
    int64_t q = (int64_t)floorl(mag);
    long double rem = mag - (long double)q;
    if (rem > 0.5L || (rem == 0.5L && (q & 1) != 0)) ++q;
    return value < 0.0L ? -q : q;
}

static uint64_t absdiff_i64(int64_t a, int64_t b)
{
    return a >= b ? (uint64_t)(a - b) : (uint64_t)(b - a);
}

static int check(int32_t real, int32_t imag, uint32_t angle, uint32_t *max_error)
{
    quantiva_cpx_q input = {real, imag}, output = {71, 93};
    const quantiva_cpx_q sentinel = output;
    const long double theta = (long double)angle * (2.0L * acosl(-1.0L)) / 4294967296.0L;
    const int64_t expected_real = round_even((long double)real * cosl(theta) - (long double)imag * sinl(theta));
    const int64_t expected_imag = round_even((long double)real * sinl(theta) + (long double)imag * cosl(theta));
    const int expected_fit = expected_real >= INT32_MIN && expected_real <= INT32_MAX &&
                             expected_imag >= INT32_MIN && expected_imag <= INT32_MAX;
    const int ok = quantiva_cpx_rotate_q(&input, angle, &output);
    if (!ok) {
        if (output.real != sentinel.real || output.imag != sentinel.imag) return 1;
        if (expected_real > (int64_t)INT32_MIN + 200 && expected_real < (int64_t)INT32_MAX - 200 &&
            expected_imag > (int64_t)INT32_MIN + 200 && expected_imag < (int64_t)INT32_MAX - 200) return 4;
        return 0; /* Exact output overflow is determined by rounded CORDIC result. */
    }
    if (!expected_fit &&
        (expected_real < (int64_t)INT32_MIN - 200 || expected_real > (int64_t)INT32_MAX + 200 ||
         expected_imag < (int64_t)INT32_MIN - 200 || expected_imag > (int64_t)INT32_MAX + 200)) return 2;
    {
        uint64_t er = absdiff_i64(output.real, expected_real);
        uint64_t ei = absdiff_i64(output.imag, expected_imag);
        if (er > *max_error) *max_error = (uint32_t)er;
        if (ei > *max_error) *max_error = (uint32_t)ei;
        if (er > 64u || ei > 64u) {
            fprintf(stderr, "r=%ld i=%ld angle=%lu got=(%ld,%ld) want=(%ld,%ld) error=(%lu,%lu)\n",
                    (long)real, (long)imag, (unsigned long)angle,
                    (long)output.real, (long)output.imag,
                    (long)expected_real, (long)expected_imag,
                    (unsigned long)er, (unsigned long)ei);
            return 3;
        }
    }
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    static const uint32_t angles[] = {0u, UINT32_C(0x20000000), UINT32_C(0x40000000),
        UINT32_C(0x60000000), UINT32_C(0x80000000), UINT32_C(0xa0000000),
        UINT32_C(0xc0000000), UINT32_C(0xe0000000), UINT32_MAX};
    uint32_t a, b, c, n, state = UINT32_C(0x3290c0de), max_error = 0u;
    for (a = 0u; a < 7u; ++a)
        for (b = 0u; b < 7u; ++b)
            for (c = 0u; c < 9u; ++c) {
                int result = check(edge[a], edge[b], angles[c], &max_error);
                if (result) return 10 + result;
            }
    for (n = 0u; n < UINT32_C(100000); ++n) {
        int result = check(next_i32(&state), next_i32(&state), next_random(&state), &max_error);
        if (result) return 20 + result;
    }
    {
        quantiva_cpx_q extreme = {INT32_MIN, INT32_MIN};
        quantiva_cpx_q output = {71, 93};
        if (quantiva_cpx_rotate_q(&extreme, UINT32_C(0x20000000), &output) ||
            output.real != 71 || output.imag != 93) return 32;
    }
    {
        quantiva_cpx_q alias = {123, -456};
        if (!quantiva_cpx_rotate_q(&alias, UINT32_C(0x40000000), &alias)) return 30;
        if (quantiva_cpx_rotate_q(NULL, 0u, &alias) || quantiva_cpx_rotate_q(&alias, 0u, NULL)) return 33;
    }
    printf("PASS: 100441 rotation vectors; max observed component error %lu raw codes\n",
           (unsigned long)max_error);
    return 0;
}

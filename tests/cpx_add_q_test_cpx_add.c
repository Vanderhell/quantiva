#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/cpx_add_q.h"

static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13u;
    x ^= x >> 17u;
    x ^= x << 5u;
    *state = x;
    return x;
}

static int32_t next_i32(uint32_t *state)
{
    const uint32_t raw = next_random(state);
    const int64_t signed_value = raw <= (uint32_t)INT32_MAX
        ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)signed_value;
}

static int check(int32_t ar, int32_t ai, int32_t br, int32_t bi)
{
    const int64_t er = (int64_t)ar + br;
    const int64_t ei = (int64_t)ai + bi;
    quantiva_cpx_q a = {ar, ai};
    quantiva_cpx_q b = {br, bi};
    quantiva_cpx_q result = {INT32_C(0x12345678), -INT32_C(0x1234567)};
    const quantiva_cpx_q sentinel = result;
    const int valid = er >= INT32_MIN && er <= INT32_MAX &&
                      ei >= INT32_MIN && ei <= INT32_MAX;
    const int actual_valid = quantiva_cpx_add_q(&a, &b, &result);
    if (actual_valid != valid) return 1;
    if (valid && (result.real != (int32_t)er || result.imag != (int32_t)ei)) return 2;
    if (!valid && (result.real != sentinel.real || result.imag != sentinel.imag)) return 3;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    uint32_t i, j, k, l, state = UINT32_C(0x3281c0de);
    for (i = 0u; i < (uint32_t)(sizeof(edge) / sizeof(edge[0])); ++i) {
        for (j = 0u; j < (uint32_t)(sizeof(edge) / sizeof(edge[0])); ++j) {
            for (k = 0u; k < (uint32_t)(sizeof(edge) / sizeof(edge[0])); ++k) {
                for (l = 0u; l < (uint32_t)(sizeof(edge) / sizeof(edge[0])); ++l) {
                    const int r = check(edge[i], edge[j], edge[k], edge[l]);
                    if (r != 0) return 10 + r;
                }
            }
        }
    }
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        int r;
        int32_t ar = next_i32(&state);
        int32_t ai = next_i32(&state);
        int32_t br = next_i32(&state);
        int32_t bi = next_i32(&state);
        r = check(ar, ai, br, bi);
        if (r != 0) return 20 + r;
    }
    {
        quantiva_cpx_q a = {1, 2};
        quantiva_cpx_q b = {3, 4};
        if (!quantiva_cpx_add_q(&a, &b, &a) || a.real != 4 || a.imag != 6) return 30;
        if (!quantiva_cpx_add_q(&b, &a, &b) || b.real != 7 || b.imag != 10) return 31;
        a.real = INT32_MAX;
        a.imag = 2;
        b.real = 1;
        b.imag = 3;
        if (quantiva_cpx_add_q(&a, &b, &a) || a.real != INT32_MAX || a.imag != 2) return 32;
        if (quantiva_cpx_add_q(NULL, &b, &a)) return 33;
    }
    return 0;
}

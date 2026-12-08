#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <quantiva/cpx_conj_q.h>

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
    uint32_t raw = next_random(state);
    int64_t value = raw <= (uint32_t)INT32_MAX
        ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)value;
}

static int check(int32_t real, int32_t imag)
{
    quantiva_cpx_q input = {real, imag};
    quantiva_cpx_q output = {INT32_C(12345), -INT32_C(12345)};
    const quantiva_cpx_q sentinel = output;
    const int expected_valid = imag != INT32_MIN;
    const int actual_valid = quantiva_cpx_conj_q(&input, &output);
    if (actual_valid != expected_valid) return 1;
    if (expected_valid && (output.real != real || output.imag != -imag)) return 2;
    if (!expected_valid && (output.real != sentinel.real || output.imag != sentinel.imag)) return 3;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    uint32_t i, j, n, state = UINT32_C(0x3284c0de);
    for (i = 0u; i < 7u; ++i)
        for (j = 0u; j < 7u; ++j) {
            int r = check(edge[i], edge[j]);
            if (r != 0) return 10 + r;
        }
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        int r = check(next_i32(&state), next_i32(&state));
        if (r != 0) return 20 + r;
    }
    {
        quantiva_cpx_q value = {INT32_MIN, 7};
        if (!quantiva_cpx_conj_q(&value, &value) || value.real != INT32_MIN || value.imag != -7) return 30;
        value.imag = INT32_MIN;
        if (quantiva_cpx_conj_q(&value, &value) || value.real != INT32_MIN || value.imag != INT32_MIN) return 31;
        if (quantiva_cpx_conj_q(NULL, &value) || quantiva_cpx_conj_q(&value, NULL)) return 32;
    }
    return 0;
}

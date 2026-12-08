#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <quantiva/cpx_mag2_q.h>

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

static int check(int32_t r, int32_t i, unsigned bits)
{
    const uint64_t divisor = UINT64_C(1) << bits;
    const int64_t r64 = r, i64 = i;
    const uint64_t sum = (uint64_t)(r64 * r64) + (uint64_t)(i64 * i64);
    uint64_t expected = sum / divisor;
    const uint64_t remainder = sum % divisor;
    uint32_t output = UINT32_C(0x12345678);
    const uint32_t sentinel = output;
    if (remainder > divisor - remainder ||
        (remainder == divisor - remainder && (expected & 1u) != 0u)) ++expected;
    {
        const int rounded_valid = expected <= UINT32_MAX;
        quantiva_cpx_q value = {r, i};
        const int actual = quantiva_cpx_mag2_q(&value, bits, &output);
        if (actual != rounded_valid) return 1;
        if (rounded_valid && output != (uint32_t)expected) return 2;
        if (!rounded_valid && output != sentinel) return 3;
    }
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    static const unsigned scales[] = {0u, 1u, 16u, 31u};
    uint32_t i, j, n, state = UINT32_C(0x3285c0de);
    for (i = 0u; i < 7u; ++i)
        for (j = 0u; j < 7u; ++j)
            for (n = 0u; n < 4u; ++n) {
                const int result = check(edge[i], edge[j], scales[n]);
                if (result != 0) return 10 + result;
            }
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        const unsigned bits = next_random(&state) % 32u;
        const int result = check(next_i32(&state), next_i32(&state), bits);
        if (result != 0) return 20 + result;
    }
    {
        quantiva_cpx_q value = {INT32_MIN, 0};
        uint32_t output = 0u;
        if (!quantiva_cpx_mag2_q(&value, 31u, &output) || output != UINT32_C(0x80000000)) return 30;
        if (quantiva_cpx_mag2_q(&value, 0u, &output) || output != UINT32_C(0x80000000)) return 31;
        if (quantiva_cpx_mag2_q(&value, 32u, &output) || output != UINT32_C(0x80000000)) return 32;
        if (quantiva_cpx_mag2_q(NULL, 16u, &output) || quantiva_cpx_mag2_q(&value, 16u, NULL)) return 33;
    }
    return 0;
}

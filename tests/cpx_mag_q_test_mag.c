#include <limits.h>
#include <stdint.h>
#include <stddef.h>
#include <quantiva/cpx_mag_q.h>
#include <quantiva/q_hypot2.h>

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
    int64_t wide = raw <= (uint32_t)INT32_MAX
        ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)wide;
}

static uint64_t oracle_isqrt(uint64_t value)
{
    uint64_t root = 0u;
    uint64_t bit = UINT64_C(1) << 62;
    while (bit > value) bit >>= 2u;
    while (bit != 0u) {
        if (value >= root + bit) {
            value -= root + bit;
            root = (root >> 1u) + bit;
        } else {
            root >>= 1u;
        }
        bit >>= 2u;
    }
    return root;
}

static int check(int32_t real, int32_t imag)
{
    quantiva_cpx_q value = {real, imag};
    uint32_t actual = UINT32_C(0xdeadbeef);
    const int64_t r = real, i = imag;
    const uint64_t squared = (uint64_t)(r * r) + (uint64_t)(i * i);
    uint64_t expected = oracle_isqrt(squared);
    const uint64_t delta = squared - expected * expected;
    if (delta > expected) ++expected;
    if (!quantiva_cpx_mag_q(&value, &actual) || actual != (uint32_t)expected) return 1;
    return 0;
}

int main(void)
{
    static const int32_t edges[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX};
    uint32_t a, b, n, state = UINT32_C(0x3286c0de);
    for (a = 0u; a < 7u; ++a)
        for (b = 0u; b < 7u; ++b) {
            int result = check(edges[a], edges[b]);
            if (result) return 10 + result;
        }
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        int result = check(next_i32(&state), next_i32(&state));
        if (result) return 20 + result;
    }
    {
        quantiva_cpx_q value = {INT32_MIN, INT32_MIN};
        uint32_t output = UINT32_C(0x55aa55aa);
        if (!quantiva_cpx_mag_q(&value, &output) || output != UINT32_C(3037000500)) return 30;
        if (quantiva_cpx_mag_q(NULL, &output) || output != UINT32_C(3037000500)) return 31;
        if (quantiva_cpx_mag_q(&value, NULL)) return 32;
    }
    return 0;
}

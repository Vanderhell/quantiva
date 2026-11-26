#include "quantiva/cpx_peak_power_q.h"
#include <stdint.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 uint128_t;
#else
#error "This differential test requires a compiler with 128-bit integer support"
#endif
#include <stddef.h>

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t as_i32(uint32_t bits)
{
    if (bits <= INT32_MAX) return (int32_t)bits;
    return (int32_t)(-1 - (int64_t)(UINT32_MAX - bits));
}

int main(void)
{
    quantiva_cpx_q samples[32];
    uint32_t seed = UINT32_C(0x3317C0DE);
    size_t iteration;
    for (iteration = 0u; iteration < 200000u; ++iteration) {
        const size_t count = 1u + (size_t)(next_u32(&seed) % 32u);
        uint128_t expected = 0u;
        uint64_t actual = 0u;
        size_t i;
        for (i = 0u; i < count; ++i) {
            const int32_t real = as_i32(next_u32(&seed));
            const int32_t imag = as_i32(next_u32(&seed));
            const int64_t r = real, q = imag;
            const uint128_t metric = (uint128_t)(r*r) +
                                              (uint128_t)(q*q);
            samples[i] = (quantiva_cpx_q){real, imag};
            if (metric > expected) expected = metric;
        }
        if (!quantiva_cpx_peak_power_q(samples, count, &actual) ||
            (uint128_t)actual != expected) return 1;
    }
    return 0;
}

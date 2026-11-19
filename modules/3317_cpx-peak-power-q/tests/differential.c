#include "../include/pc_cpx_peak_power_q.h"
#include <stdint.h>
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
    pc_cpx_q samples[32];
    uint32_t seed = UINT32_C(0x3317C0DE);
    size_t iteration;
    for (iteration = 0u; iteration < 200000u; ++iteration) {
        const size_t count = 1u + (size_t)(next_u32(&seed) % 32u);
        unsigned __int128 expected = 0u;
        uint64_t actual = 0u;
        size_t i;
        for (i = 0u; i < count; ++i) {
            const int32_t real = as_i32(next_u32(&seed));
            const int32_t imag = as_i32(next_u32(&seed));
            const int64_t r = real, q = imag;
            const unsigned __int128 metric = (unsigned __int128)(r*r) +
                                              (unsigned __int128)(q*q);
            samples[i] = (pc_cpx_q){real, imag};
            if (metric > expected) expected = metric;
        }
        if (!pc_cpx_peak_power_q(samples, count, &actual) ||
            (unsigned __int128)actual != expected) return 1;
    }
    return 0;
}

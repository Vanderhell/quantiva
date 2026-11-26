#include "quantiva/cpx_rms_q.h"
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

static uint32_t oracle(const quantiva_cpx_q *samples, uint32_t count)
{
    uint128_t total = 0u;
    uint64_t low = 0u, high = UINT64_C(3037000501);
    uint64_t root;
    uint32_t i;
    for (i = 0u; i < count; ++i) {
        const int64_t r = samples[i].real, q = samples[i].imag;
        total += (uint128_t)(r*r) + (uint128_t)(q*q);
    }
    while (low + 1u < high) {
        const uint64_t mid = low + (high - low) / 2u;
        if ((uint128_t)mid * mid * count <= total) low = mid;
        else high = mid;
    }
    root = low;
    if (4u * total > (uint128_t)(2u * root + 1u) *
                     (2u * root + 1u) * count ||
        (4u * total == (uint128_t)(2u * root + 1u) *
                      (2u * root + 1u) * count && (root & 1u) != 0u))
        ++root;
    return (uint32_t)root;
}

int main(void)
{
    quantiva_cpx_q samples[32];
    uint32_t seed = UINT32_C(0x3318C0DE);
    uint32_t iteration;
    for (iteration = 0u; iteration < 200000u; ++iteration) {
        const uint32_t count = 1u + next_u32(&seed) % 32u;
        uint32_t actual = 0u, i;
        for (i = 0u; i < count; ++i) {
            samples[i].real = as_i32(next_u32(&seed));
            samples[i].imag = as_i32(next_u32(&seed));
        }
        if (!quantiva_cpx_rms_q(samples, count, &actual) ||
            actual != oracle(samples, count)) return 1;
    }
    return 0;
}

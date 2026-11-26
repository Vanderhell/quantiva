#include "quantiva/cpx_symbol_slicer_q.h"
#include <stdint.h>
#include <stddef.h>
#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 uint128_t;
#else
#error "This differential test requires a compiler with 128-bit integer support"
#endif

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

static uint128_t metric(quantiva_cpx_q sample, quantiva_cpx_q symbol)
{
    const int64_t dx = (int64_t)sample.real - symbol.real;
    const int64_t dy = (int64_t)sample.imag - symbol.imag;
    const uint128_t x = dx < 0 ? (uint128_t)(-dx) : (uint128_t)dx;
    const uint128_t y = dy < 0 ? (uint128_t)(-dy) : (uint128_t)dy;
    return x*x + y*y;
}

int main(void)
{
    quantiva_cpx_q constellation[16];
    uint32_t seed = UINT32_C(0x3313C0DE);
    size_t iteration;
    for (iteration = 0u; iteration < 200000u; ++iteration) {
        const quantiva_cpx_q sample = {as_i32(next_u32(&seed)), as_i32(next_u32(&seed))};
        const size_t count = 1u + (size_t)(next_u32(&seed) % 16u);
        uint128_t best_metric;
        size_t expected = 0u, actual = SIZE_MAX, i;
        for (i = 0u; i < count; ++i) {
            constellation[i].real = as_i32(next_u32(&seed));
            constellation[i].imag = as_i32(next_u32(&seed));
        }
        best_metric = metric(sample, constellation[0]);
        for (i = 1u; i < count; ++i) {
            const uint128_t current = metric(sample, constellation[i]);
            if (current < best_metric) {
                best_metric = current;
                expected = i;
            }
        }
        if (!quantiva_cpx_symbol_slicer_q(sample, constellation, count, &actual) ||
            actual != expected) return 1;
    }
    return 0;
}

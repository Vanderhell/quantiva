#include "roundmath/pc_cpx_clamp_mag_q.h"
#include "../../3289_rm_cpx_normalize_q/implementation/pc_cpx_normalize_q.h"
#include "roundmath/pc_cpx_mul_q.h"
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
    const uint32_t raw = next_random(state);
    const int64_t v = raw <= UINT32_C(0x7fffffff) ? (int64_t)raw
        : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)v;
}

int main(void)
{
    uint32_t state = UINT32_C(0x3298f00d), n, overshoots = 0u;
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        const pc_cpx_q input = {next_i32(&state), next_i32(&state)};
        const uint32_t limit = next_random(&state) & UINT32_C(0x7fffffff);
        pc_cpx_q clamped, normalized, composed;
        const pc_cpx_q factor = {(int32_t)limit, 0};
        const uint64_t limit_sq = (uint64_t)limit * limit;
        uint64_t composed_sq;
        if (!pc_cpx_clamp_mag_q(&input, limit, &clamped)) return 1;
        if (pc_cpx_normalize_q(&input, &normalized) &&
            pc_cpx_mul_q(&normalized, &factor, 30u, &composed)) {
            composed_sq = (uint64_t)((int64_t)composed.real * composed.real) +
                          (uint64_t)((int64_t)composed.imag * composed.imag);
            if (composed_sq > limit_sq) {
                ++overshoots;
                if ((uint64_t)((int64_t)clamped.real * clamped.real) +
                    (uint64_t)((int64_t)clamped.imag * clamped.imag) > limit_sq) return 2;
            }
        }
    }
    printf("1,000,000 normalize+scale comparisons; overshoots=%u\n", overshoots);
    return 0;
}

#include "roundmath/pc_cpx_clamp_mag_q.h"
#include "../../3289_rm_cpx_normalize_q/implementation/pc_cpx_normalize_q.h"
#include "roundmath/pc_cpx_mul_q.h"
#include <limits.h>
#include <stdint.h>

__extension__ typedef unsigned __int128 uint128_t;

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
    const int64_t v = raw <= (uint32_t)INT32_MAX ? (int64_t)raw
        : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)v;
}

static uint64_t sqrt_ceil_oracle(uint64_t value)
{
    uint64_t low = 0u, high = UINT64_C(4294967296);
    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if ((uint128_t)middle * middle < value) low = middle;
        else high = middle;
    }
    return (uint128_t)low * low == value ? low : high;
}

static int32_t scaled_component(int32_t value, uint32_t limit, uint64_t denominator)
{
    const uint64_t magnitude = value < 0 ? UINT64_C(0) - (uint64_t)(int64_t)value
                                          : (uint64_t)value;
    const uint64_t q = magnitude * limit / denominator;
    return value < 0 ? -(int32_t)q : (int32_t)q;
}

static int check(pc_cpx_q input, uint32_t limit)
{
    pc_cpx_q output = {71, 93};
    const uint64_t x = input.real < 0 ? UINT64_C(0) - (uint64_t)(int64_t)input.real
                                      : (uint64_t)input.real;
    const uint64_t y = input.imag < 0 ? UINT64_C(0) - (uint64_t)(int64_t)input.imag
                                      : (uint64_t)input.imag;
    const uint64_t squared = x*x + y*y;
    const uint64_t limit_squared = (uint64_t)limit * limit;
    int32_t er, ei;
    int status;
    if (squared <= limit_squared) { er = input.real; ei = input.imag; }
    else {
        const uint64_t denominator = sqrt_ceil_oracle(squared);
        er = scaled_component(input.real, limit, denominator);
        ei = scaled_component(input.imag, limit, denominator);
    }
    status = pc_cpx_clamp_mag_q(&input, limit, &output);
    if (!status || output.real != er || output.imag != ei) return 1;
    if ((uint64_t)((int64_t)output.real * output.real) +
        (uint64_t)((int64_t)output.imag * output.imag) > limit_squared) return 2;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1,
                                   INT32_MAX - 1, INT32_MAX};
    static const uint32_t limits[] = {0u, 1u, 5u, INT32_MAX, UINT32_MAX};
    uint32_t state = UINT32_C(0x3298c0de), n;
    unsigned x, y, m;
    for (x = 0u; x < 7u; ++x)
        for (y = 0u; y < 7u; ++y)
            for (m = 0u; m < 5u; ++m)
                if (check((pc_cpx_q){edge[x], edge[y]}, limits[m])) return 10;
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        const pc_cpx_q input = {next_i32(&state), next_i32(&state)};
        if (check(input, next_random(&state))) return 20;
    }
    {
        pc_cpx_q value = {INT32_MIN, INT32_MIN}, output = {71, 93};
        if (pc_cpx_clamp_mag_q(&value, 0u, NULL) ||
            output.real != 71 || output.imag != 93) return 30;
        if (pc_cpx_clamp_mag_q(NULL, 0u, &output) ||
            output.real != 71 || output.imag != 93) return 31;
        if (!pc_cpx_clamp_mag_q(&value, 0u, &value) ||
            value.real != 0 || value.imag != 0) return 32;
    }
    return 0;
}

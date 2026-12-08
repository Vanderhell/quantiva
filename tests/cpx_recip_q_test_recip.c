#include <quantiva/cpx_recip_q.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

__extension__ typedef __int128 int128_t;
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
    const int64_t wide = raw <= (uint32_t)INT32_MAX ? (int64_t)raw
        : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)wide;
}

static int expected(int64_t value, uint64_t denominator, unsigned bits, int32_t *out)
{
    const int negative = value < 0;
    const uint128_t magnitude = negative ? (uint128_t)(-(int128_t)value)
                                          : (uint128_t)value;
    const uint128_t scaled = magnitude << (2u * bits);
    uint128_t q = scaled / denominator;
    const uint128_t rem = scaled % denominator;
    if (rem > denominator - rem || (rem == denominator - rem && (q & 1u))) ++q;
    if (negative) {
        if (q > ((uint128_t)1u << 31u)) return 0;
        *out = q == ((uint128_t)1u << 31u) ? INT32_MIN : -(int32_t)q;
    } else {
        if (q > INT32_MAX) return 0;
        *out = (int32_t)q;
    }
    return 1;
}

static int check(quantiva_cpx_q input, unsigned bits)
{
    quantiva_cpx_q out = {91, 73};
    const uint64_t norm = (uint64_t)((int64_t)input.real * input.real) +
                          (uint64_t)((int64_t)input.imag * input.imag);
    int32_t er, ei;
    const int expected_ok = norm != 0u && expected(input.real, norm, bits, &er) &&
                            expected(-(int64_t)input.imag, norm, bits, &ei);
    const int ok = quantiva_cpx_recip_q(&input, bits, &out);
    if (ok != expected_ok) return 1;
    if (ok && (out.real != er || out.imag != ei)) return 2;
    if (!ok && (out.real != 91 || out.imag != 73)) return 3;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {INT32_MIN, INT32_MIN + 1, -1, 0, 1,
                                   INT32_MAX - 1, INT32_MAX};
    static const unsigned scales[] = {0u, 1u, 16u, 30u, 31u};
    uint32_t r, i, s, n, state = UINT32_C(0x3293c0de);
    for (r = 0u; r < 7u; ++r)
        for (i = 0u; i < 7u; ++i)
            for (s = 0u; s < 5u; ++s) {
                const int status = check((quantiva_cpx_q){edge[r], edge[i]}, scales[s]);
                if (status) return 10 + status;
            }
    for (n = 0u; n < UINT32_C(1000000); ++n) {
        const quantiva_cpx_q input = {next_i32(&state), next_i32(&state)};
        const int status = check(input, next_random(&state) % 32u);
        if (status) return 20 + status;
    }
    {
        quantiva_cpx_q input = {INT32_MIN, 0}, output = {91, 73};
        if (!quantiva_cpx_recip_q(&input, 31u, &output) ||
            output.real != INT32_MIN || output.imag != 0) return 30;
        input = (quantiva_cpx_q){0, 0}; output = (quantiva_cpx_q){91, 73};
        if (quantiva_cpx_recip_q(&input, 16u, &output) ||
            output.real != 91 || output.imag != 73) return 31;
        input = (quantiva_cpx_q){INT32_MIN, INT32_MIN};
        if (!quantiva_cpx_recip_q(&input, 31u, &input) ||
            input.real != -(INT32_C(1) << 30) || input.imag != (INT32_C(1) << 30)) return 32;
        if (quantiva_cpx_recip_q(NULL, 16u, &output) ||
            quantiva_cpx_recip_q(&input, 32u, &output) ||
            quantiva_cpx_recip_q(&input, 16u, NULL)) return 33;
    }
    return 0;
}

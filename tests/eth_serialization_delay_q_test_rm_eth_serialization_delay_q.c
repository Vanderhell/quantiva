#include "quantiva/eth_serialization_delay_q.h"

#include <stddef.h>
#include <stdint.h>

static uint32_t state = UINT32_C(0x4077C0DE);

static uint32_t next_u32(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static uint64_t oracle_nearest_even(uint32_t bits, uint32_t rate)
{
    const uint64_t numerator = (uint64_t)bits * UINT64_C(1000000000);
    const uint64_t q = numerator / rate;
    const uint64_t r = numerator % rate;
    const uint64_t twice_r = r * UINT64_C(2);
    return q + ((twice_r > rate || (twice_r == rate && (q & 1u) != 0u)) ? 1u : 0u);
}

int main(void)
{
    uint32_t bits;
    uint32_t rate;
    uint64_t out;
    uint64_t expected;
    uint32_t i;

    out = UINT64_C(0xA55AA55AA55AA55A);
    if (quantiva_eth_serialization_delay_q(1u, 0u, &out) ||
        out != UINT64_C(0xA55AA55AA55AA55A)) return 1;
    if (quantiva_eth_serialization_delay_q(1u, 1u, NULL)) return 2;
    if (!quantiva_eth_serialization_delay_q(0u, 1u, &out) || out != 0u) return 3;

    /* Exact half-nanosecond ties: even lower quotient stays; odd increments. */
    if (!quantiva_eth_serialization_delay_q(1u, UINT32_C(2000000000), &out) || out != 0u) return 4;
    if (!quantiva_eth_serialization_delay_q(3u, UINT32_C(2000000000), &out) || out != 2u) return 5;

    /* Exhaustive reduced domain and monotonicity. */
    for (rate = 1u; rate <= 256u; ++rate) {
        uint64_t previous = 0u;
        for (bits = 0u; bits <= 1024u; ++bits) {
            if (!quantiva_eth_serialization_delay_q(bits, rate, &out)) return 6;
            expected = oracle_nearest_even(bits, rate);
            if (out != expected || out < previous) return 7;
            previous = out;
        }
    }

    /* Full-width deterministic differential. */
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        bits = next_u32();
        rate = next_u32();
        if (rate == 0u) rate = 1u;
        if (!quantiva_eth_serialization_delay_q(bits, rate, &out)) return 8;
        if (out != oracle_nearest_even(bits, rate)) return 9;
    }

    if (!quantiva_eth_serialization_delay_q(UINT32_MAX, 1u, &out) ||
        out != UINT64_C(4294967295000000000)) return 10;
    if (!quantiva_eth_serialization_delay_q(UINT32_MAX, UINT32_MAX, &out) ||
        out != UINT64_C(1000000000)) return 11;
    return 0;
}

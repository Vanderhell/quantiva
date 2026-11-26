#include "quantiva/gate_counter_hz_q.h"
#include <assert.h>
#include <stddef.h>
#include <stdint.h>

static uint32_t rounded_reference(uint32_t cycles, uint32_t timer_hz,
                                  uint32_t gate_ticks)
{
    uint64_t product = (uint64_t)cycles * timer_hz;
    uint64_t scaled = product * UINT64_C(65536);
    uint64_t q = scaled / gate_ticks;
    uint64_t r = scaled % gate_ticks;
    if (r * 2u > gate_ticks || (r * 2u == gate_ticks && (q & 1u) != 0u)) ++q;
    assert(q <= UINT32_MAX);
    return (uint32_t)q;
}

int main(void)
{
    uint32_t out = UINT32_C(0xdeadbeef);
    uint32_t cycles, timer_hz, gate_ticks;

    assert(quantiva_gate_counter_hz_q(13u, UINT32_C(1000000), UINT32_C(10000), &out));
    assert(out == UINT32_C(1300) * UINT32_C(65536));
    assert(quantiva_gate_counter_hz_q(0u, UINT32_MAX, 1u, &out) && out == 0u);
    assert(quantiva_gate_counter_hz_q(UINT32_MAX, 65535u, UINT32_MAX, &out));
    assert(out == UINT32_C(65535) * UINT32_C(65536));
    assert(quantiva_gate_counter_hz_q(UINT32_MAX, 1u, 65536u, &out));
    assert(out == UINT32_MAX);

    assert(quantiva_gate_counter_hz_q(1u, 1u, 131072u, &out) && out == 0u);
    assert(quantiva_gate_counter_hz_q(3u, 1u, 131072u, &out) && out == 2u);
    assert(quantiva_gate_counter_hz_q(5u, 1u, 131072u, &out) && out == 2u);
    assert(quantiva_gate_counter_hz_q(7u, 1u, 131072u, &out) && out == 4u);

    out = UINT32_C(0xdeadbeef);
    assert(!quantiva_gate_counter_hz_q(1u, 1u, 0u, &out) && out == UINT32_C(0xdeadbeef));
    assert(!quantiva_gate_counter_hz_q(UINT32_MAX, UINT32_MAX, 1u, &out) && out == UINT32_C(0xdeadbeef));
    /* Exact raw result UINT32_MAX + 0.5 rounds to even 2^32 and must fail. */
    assert(!quantiva_gate_counter_hz_q(2047u, 4196353u, 131072u, &out) &&
           out == UINT32_C(0xdeadbeef));
    assert(!quantiva_gate_counter_hz_q(65536u, 1u, 1u, &out) &&
           out == UINT32_C(0xdeadbeef));
    assert(!quantiva_gate_counter_hz_q(1u, 1u, 1u, NULL));

    for (cycles = 0u; cycles < 32u; ++cycles) {
        for (timer_hz = 0u; timer_hz < 32u; ++timer_hz) {
            for (gate_ticks = 1u; gate_ticks < 32u; ++gate_ticks) {
                assert(quantiva_gate_counter_hz_q(cycles, timer_hz, gate_ticks, &out));
                assert(out == rounded_reference(cycles, timer_hz, gate_ticks));
            }
        }
    }
    return 0;
}

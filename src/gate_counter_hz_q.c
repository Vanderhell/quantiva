#include "quantiva/gate_counter_hz_q.h"
#include <stddef.h>

bool quantiva_gate_counter_hz_q(uint32_t cycles, uint32_t timer_hz,
                          uint32_t gate_ticks, uint32_t *frequency_q16)
{
    uint64_t product, whole, remainder;
    uint64_t scaled_remainder, fraction, fraction_remainder;
    uint64_t result, twice_remainder;

    if (frequency_q16 == NULL || gate_ticks == 0u) return false;

    product = (uint64_t)cycles * (uint64_t)timer_hz;
    whole = product / gate_ticks;
    if (whole > (uint64_t)(UINT32_MAX >> 16)) return false;
    remainder = product % gate_ticks;

    /* Since remainder < gate_ticks <= UINT32_MAX, this shift fits uint64. */
    scaled_remainder = remainder << 16;
    fraction = scaled_remainder / gate_ticks;
    fraction_remainder = scaled_remainder % gate_ticks;
    result = (whole << 16) + fraction;

    twice_remainder = fraction_remainder * 2u;
    if (twice_remainder > gate_ticks ||
        (twice_remainder == gate_ticks && (result & 1u) != 0u)) {
        ++result;
    }
    if (result > UINT32_MAX) return false;

    *frequency_q16 = (uint32_t)result;
    return true;
}

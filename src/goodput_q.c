#include "quantiva/goodput_q.h"

#include <stddef.h>

bool quantiva_goodput_q(uint32_t payload_bytes, uint32_t elapsed_ticks,
                  uint32_t timer_hz, uint32_t *goodput_q16)
{
    uint64_t product, whole, remainder, scaled_remainder;
    uint64_t fraction, rounding_remainder, result;

    if (goodput_q16 == NULL || elapsed_ticks == 0u || timer_hz == 0u) {
        return false;
    }

    product = (uint64_t)payload_bytes * (uint64_t)timer_hz;
    whole = product / elapsed_ticks;
    remainder = product % elapsed_ticks;
    scaled_remainder = remainder * UINT64_C(65536);
    fraction = scaled_remainder / elapsed_ticks;
    rounding_remainder = scaled_remainder % elapsed_ticks;

    if (rounding_remainder > (uint64_t)elapsed_ticks - rounding_remainder ||
        (rounding_remainder == (uint64_t)elapsed_ticks - rounding_remainder &&
         (fraction & 1u) != 0u)) {
        ++fraction;
    }

    if (whole > (UINT32_MAX >> 16u)) {
        return false;
    }
    result = whole * UINT64_C(65536) + fraction;
    if (result > UINT32_MAX) {
        return false;
    }
    *goodput_q16 = (uint32_t)result;
    return true;
}

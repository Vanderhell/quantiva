#include "quantiva/eth_serialization_delay_q.h"

#include <stddef.h>

bool quantiva_eth_serialization_delay_q(uint32_t serialized_bits,
                                  uint32_t link_rate_bps,
                                  uint64_t *delay_ns)
{
    uint64_t numerator;
    uint64_t quotient;
    uint64_t remainder;

    if (delay_ns == NULL || link_rate_bps == 0u) {
        return false;
    }

    numerator = (uint64_t)serialized_bits * UINT64_C(1000000000);
    quotient = numerator / link_rate_bps;
    remainder = numerator % link_rate_bps;

    if (remainder > (uint64_t)link_rate_bps - remainder ||
        (remainder == (uint64_t)link_rate_bps - remainder &&
         (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    *delay_ns = quotient;
    return true;
}

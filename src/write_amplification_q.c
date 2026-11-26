#include "quantiva/write_amplification_q.h"

#include <stddef.h>

bool quantiva_write_amplification_q(uint32_t physical_bytes,
                              uint32_t host_bytes,
                              uint32_t *waf_q16)
{
    uint64_t scaled, quotient, remainder;

    if (waf_q16 == NULL || host_bytes == 0u) return false;

    scaled = (uint64_t)physical_bytes * UINT64_C(65536);
    quotient = scaled / host_bytes;
    remainder = scaled % host_bytes;
    if (remainder > (uint64_t)host_bytes - remainder ||
        (remainder == (uint64_t)host_bytes - remainder &&
         (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }

    if (quotient > UINT32_MAX) return false;
    *waf_q16 = (uint32_t)quotient;
    return true;
}

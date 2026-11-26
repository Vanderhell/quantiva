#include "quantiva/runtime_active_ratio_q.h"
#include <stddef.h>

bool quantiva_runtime_active_ratio_q(uint64_t active_ticks, uint64_t total_ticks,
                               uint32_t *ratio_q16)
{
    uint64_t q, r;
    if (ratio_q16 == NULL || total_ticks == 0u || active_ticks > total_ticks)
        return false;
    if (active_ticks == total_ticks) {
        q = UINT64_C(65536);
        r = 0u;
    } else if (active_ticks <= UINT64_MAX / UINT64_C(65536)) {
        const uint64_t scaled = active_ticks * UINT64_C(65536);
        q = scaled / total_ticks;
        r = scaled % total_ticks;
    } else {
        unsigned bit = 16u;
        q = 0u;
        r = active_ticks;
        while (bit != 0u) {
            --bit;
            q <<= 1;
            if (r >= total_ticks - r) {
                r -= total_ticks - r;
                q |= UINT64_C(1);
            } else {
                r += r;
            }
        }
    }
    if (r > total_ticks - r ||
        (r == total_ticks - r && (q & UINT64_C(1)) != 0u))
        ++q;
    if (q > UINT32_C(65536)) return false;
    *ratio_q16 = (uint32_t)q;
    return true;
}

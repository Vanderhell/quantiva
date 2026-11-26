#include "quantiva/root_interval_width_q.h"
#include <stddef.h>

bool quantiva_root_interval_width_q(int32_t lo_q, int32_t hi_q, uint32_t *width_q)
{
    if (width_q == NULL || lo_q > hi_q) return false;
    *width_q = (uint32_t)hi_q - (uint32_t)lo_q;
    return true;
}

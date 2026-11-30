#include "quantiva/root_endpoint_choose_q.h"
#include <stddef.h>

bool quantiva_root_endpoint_choose_q(int32_t lo_q, int32_t hi_q,
                              int32_t f_lo_q, int32_t f_hi_q,
                              int32_t *chosen_q)
{
    int32_t chosen;
    uint64_t hi_magnitude, lo_magnitude;
    if (chosen_q == NULL || lo_q >= hi_q) return false;
    if (f_lo_q != 0 && f_hi_q != 0 && ((f_lo_q < 0) == (f_hi_q < 0)))
        return false;
    hi_magnitude = f_hi_q < 0 ? (uint64_t)(-(int64_t)f_hi_q) : (uint64_t)f_hi_q;
    lo_magnitude = f_lo_q < 0 ? (uint64_t)(-(int64_t)f_lo_q) : (uint64_t)f_lo_q;
    chosen = hi_magnitude < lo_magnitude ? hi_q : lo_q;
    *chosen_q = chosen;
    return true;
}

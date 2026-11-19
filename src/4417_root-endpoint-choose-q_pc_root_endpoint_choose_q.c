#include "pc_root_endpoint_choose_q.h"
#include <stddef.h>
#include "roundmath/pc_abs_i64_safe_u64.h"

bool pc_root_endpoint_choose_q(int32_t lo_q, int32_t hi_q,
                              int32_t f_lo_q, int32_t f_hi_q,
                              int32_t *chosen_q)
{
    int32_t chosen;
    if (chosen_q == NULL || lo_q >= hi_q) return false;
    if (f_lo_q != 0 && f_hi_q != 0 && ((f_lo_q < 0) == (f_hi_q < 0)))
        return false;
    chosen = pc_abs_i64_safe_u64((int64_t)f_hi_q) <
             pc_abs_i64_safe_u64((int64_t)f_lo_q) ? hi_q : lo_q;
    *chosen_q = chosen;
    return true;
}

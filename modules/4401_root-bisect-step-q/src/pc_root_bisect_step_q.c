#include "pc_root_bisect_step_q.h"
#include "roundmath/range_center_i32.h"

static int sign_i32(int32_t value)
{
    return (value > 0) - (value < 0);
}

bool pc_root_bisect_step_q(const pc_root_bisect_state_q *current,
                           int32_t f_mid_q,
                           pc_root_bisect_state_q *next,
                           pc_root_bisect_status_q *status)
{
    pc_root_bisect_state_q updated;
    pc_root_bisect_status_q outcome;
    int32_t midpoint;
    int slo, shi, smid;
    if (!current || !next || !status || current->lo_q > current->hi_q) return false;
    updated = *current;
    if (current->f_lo_q == 0) {
        updated.hi_q = updated.lo_q;
        updated.f_hi_q = 0;
        outcome = RM_ROOT_BISECT_ROOT_FOUND;
    } else if (current->f_hi_q == 0) {
        updated.lo_q = updated.hi_q;
        updated.f_lo_q = 0;
        outcome = RM_ROOT_BISECT_ROOT_FOUND;
    } else {
        if (current->lo_q == current->hi_q) return false;
        slo = sign_i32(current->f_lo_q);
        shi = sign_i32(current->f_hi_q);
        if (slo == shi) return false;
        if (!pc_range_center_i32(current->lo_q, current->hi_q, &midpoint)) return false;
        if (f_mid_q == 0) {
            updated.lo_q = midpoint;
            updated.hi_q = midpoint;
            updated.f_lo_q = 0;
            updated.f_hi_q = 0;
            outcome = RM_ROOT_BISECT_ROOT_FOUND;
        } else if (midpoint == current->lo_q || midpoint == current->hi_q) {
            outcome = RM_ROOT_BISECT_GRID_EXHAUSTED;
        } else {
            smid = sign_i32(f_mid_q);
            if (smid == slo) {
                updated.lo_q = midpoint;
                updated.f_lo_q = f_mid_q;
            } else {
                updated.hi_q = midpoint;
                updated.f_hi_q = f_mid_q;
            }
            outcome = RM_ROOT_BISECT_CONTINUE;
        }
    }
    *next = updated;
    *status = outcome;
    return true;
}

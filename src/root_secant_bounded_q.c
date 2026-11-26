#include "quantiva/root_secant_bounded_q.h"

#include <stddef.h>
#include "quantiva/linear_interp_ratio_i32.h"
#include "quantiva/range_center_i32.h"

int quantiva_root_secant_bounded_q(int32_t lo_q, int32_t hi_q,
                            int32_t f_lo_q, int32_t f_hi_q,
                            int32_t *x_next_q,
                            quantiva_root_secant_bounded_q_status *status)
{
    uint32_t numerator;
    uint32_t denominator;
    int32_t proposal;
    quantiva_root_secant_bounded_q_status result;

    if (x_next_q == NULL || status == NULL || lo_q >= hi_q) {
        return 0;
    }
    if (f_lo_q == 0) {
        proposal = lo_q;
        result = QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO;
    } else if (f_hi_q == 0) {
        proposal = hi_q;
        result = QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI;
    } else {
        int64_t lo_mag;
        int64_t hi_mag;

        if ((f_lo_q < 0) == (f_hi_q < 0)) {
            return 0;
        }
        if ((int64_t)hi_q - (int64_t)lo_q <= 1) {
            proposal = lo_q;
            result = QUANTIVA_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED;
        } else {
            lo_mag = f_lo_q < 0 ? -(int64_t)f_lo_q : f_lo_q;
            hi_mag = f_hi_q < 0 ? -(int64_t)f_hi_q : f_hi_q;
            numerator = (uint32_t)lo_mag;
            denominator = (uint32_t)(lo_mag + hi_mag);
            if (!quantiva_linear_interp_ratio_i32(lo_q, hi_q, numerator,
                                            denominator, &proposal)) {
                return 0;
            }
            result = QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT;
            if (proposal == lo_q || proposal == hi_q) {
                if (!quantiva_range_center_i32(lo_q, hi_q, &proposal)) {
                    return 0;
                }
                result = QUANTIVA_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK;
            }
        }
    }
    *x_next_q = proposal;
    *status = result;
    return 1;
}

#include "quantiva/root_newton_bounded_q.h"
#include <stddef.h>
#include "quantiva/range_center_i32.h"

static int64_t round_div_even(int64_t n, int64_t d)
{
    uint64_t a = n < 0 ? (uint64_t)(-n) : (uint64_t)n;
    uint64_t b = d < 0 ? (uint64_t)(-d) : (uint64_t)d;
    uint64_t q = a / b, r = a % b;
    int negative = (n < 0) != (d < 0);
    if (r > b - r || (r == b - r && (q & 1u) != 0u)) ++q;
    return negative ? -(int64_t)q : (int64_t)q;
}

int quantiva_root_newton_bounded_q(int32_t lo_q, int32_t hi_q,
                            int32_t x_q, int32_t f_q, int32_t derivative_q,
                            uint8_t q_bits, int32_t *next_q,
                            quantiva_root_newton_bounded_q_status *status)
{
    int32_t proposal;
    int64_t scaled, delta, candidate;
    quantiva_root_newton_bounded_q_status result;
    if (next_q == NULL || status == NULL || lo_q >= hi_q ||
        x_q < lo_q || x_q > hi_q || q_bits > 31u) return 0;
    if (f_q == 0) {
        proposal = x_q;
        result = QUANTIVA_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND;
    } else {
        if (derivative_q == 0) return 0;
        if ((int64_t)hi_q - lo_q <= 1) {
            proposal = lo_q;
            result = QUANTIVA_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED;
        } else {
            scaled = (int64_t)f_q * ((int64_t)1 << q_bits);
            delta = round_div_even(scaled, derivative_q);
            candidate = (int64_t)x_q - delta;
            if (candidate <= lo_q || candidate >= hi_q || candidate == x_q) {
                if (!quantiva_range_center_i32(lo_q, hi_q, &proposal)) return 0;
                if (proposal == x_q) {
                    if ((int64_t)proposal + 1 < hi_q) ++proposal;
                    else if ((int64_t)proposal - 1 > lo_q) --proposal;
                    else {
                        result = QUANTIVA_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED;
                        goto done;
                    }
                }
                result = QUANTIVA_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK;
            } else {
                proposal = (int32_t)candidate;
                result = QUANTIVA_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT;
            }
        }
    }
done:
    *next_q = proposal;
    *status = result;
    return 1;
}

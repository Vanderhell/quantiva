#include "quantiva/cubic_hermite_monotone_q.h"
#include <stddef.h>

static int64_t round_ratio_even(int64_t numerator, uint32_t denominator)
{
    int64_t q = numerator / denominator, r = numerator % denominator;
    uint64_t mag = (uint64_t)(r < 0 ? -r : r);
    if (mag > denominator - mag || (mag == denominator - mag && q % 2 != 0))
        q += numerator < 0 ? -1 : 1;
    return q;
}

static int64_t lerp_scaled(int64_t a, int64_t b, uint32_t t)
{
    int64_t numerator = a * (int64_t)(65536u - t) + b * (int64_t)t;
    return round_ratio_even(numerator, 65536u);
}

static int64_t round_div3_even(int64_t value)
{
    return round_ratio_even(value, 3u);
}

bool quantiva_cubic_hermite_monotone_q(int16_t y0_q15, int16_t y1_q15,
                                 int32_t tangent0_q15, int32_t tangent1_q15,
                                 uint32_t t_q0_16, int16_t *value_q15)
{
    int64_t y0 = y0_q15, y1 = y1_q15;
    int64_t m0 = tangent0_q15, m1 = tangent1_q15;
    int64_t delta, limit, sum;
    int reverse = y1 < y0;
    int64_t p0, p1, p2, p3, q0, q1, q2, r0, r1, result;
    if (value_q15 == NULL || t_q0_16 > 65536u) return false;
    if (reverse) { y0 = -y0; y1 = -y1; m0 = -m0; m1 = -m1; }
    delta = y1 - y0;
    if (delta == 0) { m0 = 0; m1 = 0; }
    else {
        if (m0 < 0) m0 = 0;
        if (m1 < 0) m1 = 0;
        limit = 3 * delta;
        if (m0 > limit) m0 = limit;
        if (m1 > limit) m1 = limit;
        sum = m0 + m1;
        if (sum > limit) {
            m0 = limit * m0 / sum;
            m1 = limit - m0;
        }
    }
    p0 = 3 * y0;
    p1 = p0 + m0;
    p3 = 3 * y1;
    p2 = p3 - m1;
    q0 = lerp_scaled(p0, p1, t_q0_16);
    q1 = lerp_scaled(p1, p2, t_q0_16);
    q2 = lerp_scaled(p2, p3, t_q0_16);
    r0 = lerp_scaled(q0, q1, t_q0_16);
    r1 = lerp_scaled(q1, q2, t_q0_16);
    result = round_div3_even(lerp_scaled(r0, r1, t_q0_16));
    if (reverse) result = -result;
    *value_q15 = (int16_t)result;
    return true;
}

#include "quantiva/root_secant_bounded_q.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>

static void invalid(int32_t lo, int32_t hi, int32_t fl, int32_t fh)
{
    int32_t x = 1234567;
    quantiva_root_secant_bounded_q_status s = QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI;
    assert(!quantiva_root_secant_bounded_q(lo, hi, fl, fh, &x, &s));
    assert(x == 1234567 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI);
}

int main(void)
{
    int32_t x;
    quantiva_root_secant_bounded_q_status s;
    assert(quantiva_root_secant_bounded_q(0, 10, -1, 1, &x, &s));
    assert(x == 5 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT);
    assert(quantiva_root_secant_bounded_q(-10, 10, -1, 3, &x, &s));
    assert(x == -5 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT);
    assert(quantiva_root_secant_bounded_q(0, 10, INT32_MIN, 1, &x, &s));
    assert(x == 5 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(quantiva_root_secant_bounded_q(0, 10, -1, INT32_MAX, &x, &s));
    assert(x == 5 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(quantiva_root_secant_bounded_q(INT32_MIN, INT32_MAX, -1, 1, &x, &s));
    assert(x == 0 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT);
    assert(quantiva_root_secant_bounded_q(-9, 4, 0, 5, &x, &s));
    assert(x == -9 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO);
    assert(quantiva_root_secant_bounded_q(-9, 4, -5, 0, &x, &s));
    assert(x == 4 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI);
    assert(quantiva_root_secant_bounded_q(-4, -3, -1, 1, &x, &s));
    assert(x == -4 && s == QUANTIVA_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED);
    invalid(3, 3, -1, 1);
    invalid(4, 3, -1, 1);
    invalid(0, 10, 1, 2);
    invalid(0, 10, -1, -2);
    x = 7;
    assert(!quantiva_root_secant_bounded_q(0, 10, -1, 1, NULL, &s));
    assert(!quantiva_root_secant_bounded_q(0, 10, -1, 1, &x, NULL) && x == 7);
    return 0;
}

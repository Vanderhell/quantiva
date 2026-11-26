#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_expm1_q16.h"
static int64_t div_even(int64_t n, uint64_t d)
{
    bool neg = n < 0;
    uint64_t m = neg ? (uint64_t)(-n) : (uint64_t)n;
    uint64_t q = m / d, r = m % d;
    if (r > d-r || (r == d-r && (q & 1u))) ++q;
    return neg ? -(int64_t)q : (int64_t)q;
}
bool quantiva_q_expm1_q16(int32_t x, int32_t *out)
{
    int64_t term, u, square, result;
    unsigned n, i;
    if (!out || x < -65536 || x > 32768) return false;
    term = (int64_t)x * 1024; /* x/64 in Q32.32 */
    u = term;
    for (n=2; n<=14; ++n) {
        term = div_even(term * x, UINT64_C(4194304) * n);
        u += term;
    }
    for (i=0; i<6; ++i) {
        square = div_even(u*u, UINT64_C(1)<<32);
        u = 2*u + square;
    }
    result = div_even(u, UINT64_C(1)<<16);
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *out = (int32_t)result;
    return true;
}

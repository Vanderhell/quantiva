#include "quantiva/nearest_power_ratio_u32.h"
#include <stddef.h>

static unsigned bit_length_u32(uint32_t x)
{
    unsigned n = 0u;
    while (x != 0u) { ++n; x >>= 1; }
    return n;
}

static int compare_shifted_u64(uint64_t a, uint64_t b, unsigned shift)
{
    uint64_t ahi, alo;
    if (shift == 0u) return (a > b) - (a < b);
    ahi = a >> (64u - shift);
    alo = a << shift;
    if (ahi != 0u) return 1;
    return (alo > b) - (alo < b);
}

bool quantiva_nearest_power_ratio_u32(uint32_t numerator, uint32_t denominator,
                                int8_t *exponent)
{
    int e;
    int cmp;
    uint64_t nsq, dsq;
    if (numerator == 0u || denominator == 0u || exponent == NULL) return false;
    e = (int)bit_length_u32(numerator) - (int)bit_length_u32(denominator);
    if (e >= 0) {
        uint64_t scaled_den = (uint64_t)denominator << (unsigned)e;
        if ((uint64_t)numerator < scaled_den) --e;
    } else {
        uint64_t scaled_num = (uint64_t)numerator << (unsigned)(-e);
        if (scaled_num < denominator) --e;
    }
    nsq = (uint64_t)numerator * numerator;
    dsq = (uint64_t)denominator * denominator;
    if (e >= 0)
        cmp = -compare_shifted_u64(dsq, nsq, (unsigned)(2 * e + 1));
    else
        cmp = compare_shifted_u64(nsq, dsq, (unsigned)(-2 * e - 1));
    if (cmp > 0) ++e;
    *exponent = (int8_t)e;
    return true;
}

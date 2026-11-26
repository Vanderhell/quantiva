#include "quantiva/q_decimal_error.h"

bool quantiva_q_decimal_error(int32_t q_raw, unsigned f, int32_t coefficient,
                        unsigned p, quantiva_decimal_error *out)
{
    uint64_t ten = 1, binary;
    int64_t numerator;
    unsigned i;
    if (out == 0 || f > 31u || p > 9u) return false;
    for (i = 0; i < p; ++i) ten *= UINT64_C(10);
    binary = UINT64_C(1) << f;
    /* Maximum absolute combined numerator is less than 2^63. */
    numerator = (int64_t)q_raw * (int64_t)ten -
                (int64_t)coefficient * (int64_t)binary;
    out->numerator = numerator;
    out->denominator = ten * binary;
    return true;
}

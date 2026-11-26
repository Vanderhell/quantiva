#include "quantiva/rf_path_loss_fspl_q.h"

#include <limits.h>
#include <stddef.h>

#define LN2_Q30 INT64_C(744261118)
#define TWENTY_OVER_LN10_Q24 INT64_C(145725047)
#define SCALE_Q30 UINT64_C(1073741824)
#define FSPL_CONSTANT_Q16 INT64_C(-9669982)

static int64_t divide_round_even(int64_t numerator, uint64_t denominator)
{
    const bool negative = numerator < 0;
    const uint64_t magnitude = negative ? (uint64_t)(-numerator) : (uint64_t)numerator;
    uint64_t quotient = magnitude / denominator;
    const uint64_t remainder = magnitude % denominator;

    if ((remainder > denominator - remainder) ||
        ((remainder == denominator - remainder) && ((quotient & UINT64_C(1)) != 0u))) {
        ++quotient;
    }
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

static uint64_t log_mantissa_q30(uint64_t value, unsigned *exponent)
{
    unsigned e = 0u;
    uint64_t scan = value;
    uint64_t mantissa;
    uint64_t z;
    uint64_t z2;
    uint64_t term;
    int64_t sum;

    while (scan > UINT64_C(1)) {
        scan >>= 1;
        ++e;
    }
    if (e <= 30u) {
        mantissa = value << (30u - e);
    } else {
        const unsigned shift = e - 30u;
        const uint64_t denominator = UINT64_C(1) << shift;
        mantissa = value / denominator;
        const uint64_t remainder = value % denominator;
        if ((remainder > denominator - remainder) ||
            ((remainder == denominator - remainder) && ((mantissa & UINT64_C(1)) != 0u))) {
            ++mantissa;
        }
    }

    z = (uint64_t)divide_round_even((int64_t)((mantissa - SCALE_Q30) * SCALE_Q30),
                                    mantissa + SCALE_Q30);
    z2 = (uint64_t)divide_round_even((int64_t)(z * z), SCALE_Q30);
    term = z;
    sum = (int64_t)z;
    for (unsigned n = 1u; n <= 24u; ++n) {
        term = (uint64_t)divide_round_even((int64_t)(term * z2), SCALE_Q30);
        sum += divide_round_even((int64_t)term, (uint64_t)(2u * n + 1u));
    }

    *exponent = e;
    return (uint64_t)((int64_t)e * LN2_Q30 + 2 * sum);
}

bool quantiva_rf_path_loss_fspl_q(uint32_t distance_m, uint32_t frequency_hz,
                            int32_t *loss_db_q16)
{
    uint64_t ln_product_q30;
    unsigned exponent;
    int64_t log_db_q16;
    int64_t result;

    if ((loss_db_q16 == NULL) || (distance_m == 0u) || (frequency_hz == 0u)) {
        return false;
    }

    ln_product_q30 = log_mantissa_q30((uint64_t)distance_m * frequency_hz, &exponent);
    log_db_q16 = divide_round_even((int64_t)ln_product_q30 * TWENTY_OVER_LN10_Q24,
                                   UINT64_C(1) << 38);
    result = log_db_q16 + FSPL_CONSTANT_Q16;
    if ((result < INT32_MIN) || (result > INT32_MAX)) {
        return false;
    }
    *loss_db_q16 = (int32_t)result;
    return true;
}

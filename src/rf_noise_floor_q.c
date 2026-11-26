#include "quantiva/rf_noise_floor_q.h"

#include <limits.h>
#include <stddef.h>

#define LN2_Q30 INT64_C(744261118)
#define TEN_OVER_LN10_Q24 INT64_C(72862523)
#define SCALE_Q30 UINT64_C(1073741824)
#define THERMAL_CONSTANT_Q16 INT64_C(-11401638)
#define MAX_NOISE_FIGURE_Q16 INT32_C(3276800)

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

static int64_t ln_u32_q30(uint32_t value)
{
    unsigned exponent = 0u;
    uint32_t scan = value;
    uint64_t mantissa;
    uint64_t z;
    uint64_t z2;
    uint64_t term;
    int64_t sum;

    while (scan > 1u) {
        scan >>= 1;
        ++exponent;
    }
    if (exponent <= 30u) {
    if (exponent <= 30u) {
        mantissa = (uint64_t)value << (30u - exponent);
    } else {
        const uint64_t denominator = UINT64_C(1) << (exponent - 30u);
        mantissa = (uint64_t)value / denominator;
        const uint64_t remainder = (uint64_t)value % denominator;
        if ((remainder > denominator - remainder) ||
            ((remainder == denominator - remainder) && ((mantissa & UINT64_C(1)) != 0u))) {
            ++mantissa;
        }
    }
    } else {
        const uint64_t denominator = UINT64_C(1) << (exponent - 30u);
        mantissa = (uint64_t)value / denominator;
        const uint64_t remainder = (uint64_t)value % denominator;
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
    return (int64_t)exponent * LN2_Q30 + 2 * sum;
}

bool quantiva_rf_noise_floor_q(uint32_t bandwidth_hz, int32_t noise_figure_db_q16,
                         int32_t *noise_floor_dbm_q16)
{
    int64_t thermal_db_q16;
    int64_t result;

    if ((noise_floor_dbm_q16 == NULL) || (bandwidth_hz == 0u) ||
        (noise_figure_db_q16 < 0) || (noise_figure_db_q16 > MAX_NOISE_FIGURE_Q16)) {
        return false;
    }

    thermal_db_q16 = divide_round_even(ln_u32_q30(bandwidth_hz) * TEN_OVER_LN10_Q24,
                                       UINT64_C(1) << 38);
    result = THERMAL_CONSTANT_Q16 + thermal_db_q16 + noise_figure_db_q16;
    if ((result < INT32_MIN) || (result > INT32_MAX)) {
        return false;
    }
    *noise_floor_dbm_q16 = (int32_t)result;
    return true;
}

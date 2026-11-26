#include "quantiva/dewpoint_hint_q.h"
#include "quantiva/surprisal_q.h"
#include <stddef.h>

#define RH_MAX_BP UINT16_C(10000)
#define AIR_MAX_CENTI_C INT16_C(5000)
#define DEWPOINT_MIN_CENTI_C INT64_C(-2000)
#define Q16_ONE UINT64_C(65536)
#define LN2_Q30 UINT64_C(744261118)

static uint64_t divide_round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return quotient;
}

static int64_t divide_round_even_i64(int64_t numerator, uint64_t denominator)
{
    uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator)
                                       : (uint64_t)numerator;
    uint64_t quotient = divide_round_even_u64(magnitude, denominator);
    return numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

bool quantiva_dewpoint_hint_q(uint16_t relative_humidity_bp,
                        int16_t air_temperature_centi_c,
                        int16_t *dewpoint_centi_c)
{
    uint64_t probability_numerator, temperature_numerator;
    uint32_t probability_q16, surprisal_q16;
    int64_t ln_rh_q16, temperature_term_q16, gamma_q16;
    int64_t numerator, result, denominator_signed;
    if (dewpoint_centi_c == NULL || relative_humidity_bp == 0u ||
        relative_humidity_bp > RH_MAX_BP || air_temperature_centi_c < 0 ||
        air_temperature_centi_c > AIR_MAX_CENTI_C) {
        return false;
    }
    if (relative_humidity_bp == RH_MAX_BP) {
        *dewpoint_centi_c = air_temperature_centi_c;
        return true;
    }
    probability_numerator = (uint64_t)relative_humidity_bp * Q16_ONE;
    probability_q16 = (uint32_t)divide_round_even_u64(probability_numerator,
                                                       UINT64_C(10000));
    if (probability_q16 == 0u ||
        !quantiva_surprisal_q(probability_q16, &surprisal_q16)) {
        return false;
    }
    ln_rh_q16 = -(int64_t)divide_round_even_u64(
        (uint64_t)surprisal_q16 * LN2_Q30, UINT64_C(1073741824));
    temperature_numerator = UINT64_C(17502) *
        (uint64_t)(uint16_t)air_temperature_centi_c * Q16_ONE;
    temperature_term_q16 = (int64_t)divide_round_even_u64(
        temperature_numerator,
        UINT64_C(1000) * (UINT64_C(24097) +
        (uint64_t)(uint16_t)air_temperature_centi_c));
    gamma_q16 = ln_rh_q16 + temperature_term_q16;
    denominator_signed = (int64_t)((UINT64_C(17502) * Q16_ONE) /
        UINT64_C(1000)) - gamma_q16;
    if (denominator_signed <= 0) return false;
    numerator = INT64_C(24097) * gamma_q16;
    result = divide_round_even_i64(numerator, (uint64_t)denominator_signed);
    if (result < DEWPOINT_MIN_CENTI_C ||
        result > (int64_t)air_temperature_centi_c) {
        return false;
    }
    *dewpoint_centi_c = (int16_t)result;
    return true;
}



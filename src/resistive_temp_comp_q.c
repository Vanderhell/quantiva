#include "quantiva/resistive_temp_comp_q.h"
#include <stddef.h>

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

bool quantiva_resistive_temp_comp_q(uint32_t measured_ohm,
                              int32_t delta_temp_centi_c,
                              int32_t tcr_ppm_per_c,
                              uint32_t *reference_ohm)
{
    const int64_t scale = INT64_C(100000000);
    int64_t coefficient_product;
    int64_t correction_factor;
    uint64_t numerator;
    uint64_t rounded;
    if (reference_ohm == NULL) return false;
    coefficient_product = (int64_t)tcr_ppm_per_c * (int64_t)delta_temp_centi_c;
    correction_factor = scale + coefficient_product;
    if (correction_factor <= 0) return false;
    numerator = (uint64_t)measured_ohm * UINT64_C(100000000);
    rounded = divide_round_even_u64(numerator, (uint64_t)correction_factor);
    if (rounded > UINT32_MAX) return false;
    *reference_ohm = (uint32_t)rounded;
    return true;
}

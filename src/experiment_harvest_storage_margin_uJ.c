#include "quantiva/harvest_storage_margin.h"
#include <stddef.h>

bool quantiva_experiment_harvest_storage_margin_uJ(uint32_t c_mF,
    uint32_t v_mV, uint32_t floor_mV, uint32_t load_mW,
    uint32_t duration_ms, uint32_t eta_permille, int64_t *margin_uJ)
{
    uint64_t dv2, stored_uJ, load_uJ, numerator, required_uJ;
    if (margin_uJ == NULL || c_mF == 0u || c_mF > 1000000u ||
        v_mV > 100000u || floor_mV >= v_mV || load_mW > 1000000u ||
        duration_ms > 1000000u || eta_permille == 0u || eta_permille > 1000u)
        return false;
    dv2 = (uint64_t)v_mV * v_mV - (uint64_t)floor_mV * floor_mV;
    stored_uJ = ((uint64_t)c_mF * dv2) / 2000u;
    load_uJ = (uint64_t)load_mW * duration_ms;
    numerator = load_uJ * 1000u;
    required_uJ = numerator / eta_permille + (numerator % eta_permille != 0u);
    *margin_uJ = (int64_t)stored_uJ - (int64_t)required_uJ;
    return true;
}

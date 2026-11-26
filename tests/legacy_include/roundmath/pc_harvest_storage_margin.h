#ifndef RM_EXPERIMENT_HARVEST_STORAGE_MARGIN_H
#define RM_EXPERIMENT_HARVEST_STORAGE_MARGIN_H
#include <stdbool.h>
#include <stdint.h>
/* Conservative supercapacitor usable-energy margin, in microjoules.
 * Ecap=floor(C_mF*(Vstorage_mV^2-Vfloor_mV^2)/2000).
 * Load energy at capacitor input is ceil(Pload_mW*duration_ms*1000/eff_permille).
 * Bounds are documented in result.md; failure preserves *margin_uJ. */
bool pc_experiment_harvest_storage_margin_uJ(uint32_t capacitance_mF,
    uint32_t storage_mV, uint32_t floor_mV, uint32_t load_mW,
    uint32_t duration_ms, uint32_t efficiency_permille, int64_t *margin_uJ);
#endif

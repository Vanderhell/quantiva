#ifndef RM_RESISTIVE_TEMP_COMP_Q_H
#define RM_RESISTIVE_TEMP_COMP_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Correct measured whole-ohm resistance back to the reference temperature
 * using the first-order TCR model. delta_temp_centi_c is T_measured-T_ref;
 * tcr_ppm_per_c is signed ppm/degree C. Nearest-even whole ohm. A nonpositive
 * correction factor or unrepresentable result fails without changing output. */
bool pc_resistive_temp_comp_q(uint32_t measured_ohm,
                              int32_t delta_temp_centi_c,
                              int32_t tcr_ppm_per_c,
                              uint32_t *reference_ohm);
#endif
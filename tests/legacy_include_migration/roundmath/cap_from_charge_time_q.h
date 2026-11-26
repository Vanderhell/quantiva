/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_CAP_FROM_CHARGE_TIME_Q_H
#define PC_COLLECTION2_CAP_FROM_CHARGE_TIME_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_cap_from_charge_time_q(uint32_t current_uA, uint32_t elapsed_us,
                               uint32_t delta_voltage_mV,
                               uint64_t *capacitance_nF);
#endif

#ifndef QUANTIVA_API_CAP_FROM_CHARGE_TIME_Q_H
#define QUANTIVA_API_CAP_FROM_CHARGE_TIME_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_cap_from_charge_time_q(uint32_t current_uA, uint32_t elapsed_us,
                               uint32_t delta_voltage_mV,
                               uint64_t *capacitance_nF);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CAP_FROM_CHARGE_TIME_Q_H */


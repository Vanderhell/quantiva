#ifndef QUANTIVA_API_ALTITUDE_PRESSURE_HINT_Q_H
#define QUANTIVA_API_ALTITUDE_PRESSURE_HINT_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ISA troposphere pressure estimate for 0..11,000,000 mm altitude.
 * False for null output/out-of-range altitude; failure preserves output. */
bool quantiva_altitude_pressure_hint_q(uint32_t altitude_mm, uint32_t *pressure_pa);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ALTITUDE_PRESSURE_HINT_Q_H */


#ifndef RM_ALTITUDE_PRESSURE_HINT_Q_H
#define RM_ALTITUDE_PRESSURE_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>
/* ISA troposphere pressure estimate for 0..11,000,000 mm altitude.
 * False for null output/out-of-range altitude; failure preserves output. */
bool pc_altitude_pressure_hint_q(uint32_t altitude_mm, uint32_t *pressure_pa);
#endif

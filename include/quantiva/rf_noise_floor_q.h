#ifndef QUANTIVA_API_RF_NOISE_FLOOR_Q_H
#define QUANTIVA_API_RF_NOISE_FLOOR_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* 290 K receiver thermal floor: 10log10(k*T*B/1mW)+NF.
 * bandwidth_hz must be positive; noise_figure_db_q16 is Q16.16 dB in [0,50].
 * Output is signed Q16.16 dBm, within 2 raw codes of the ideal nearest-even
 * result. Invalid calls return false and preserve the output. */
bool quantiva_rf_noise_floor_q(uint32_t bandwidth_hz, int32_t noise_figure_db_q16,
                         int32_t *noise_floor_dbm_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RF_NOISE_FLOOR_Q_H */


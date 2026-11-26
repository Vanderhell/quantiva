#ifndef QUANTIVA_API_RF_PATH_LOSS_FSPL_Q_H
#define QUANTIVA_API_RF_PATH_LOSS_FSPL_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* ITU-R P.525 free-space loss for positive distance in metres and frequency in
 * hertz. Output is signed Q16.16 dB, nearest-even. On invalid input, output is
 * unchanged. Error versus the ideal P.525 equation is bounded by 2 raw Q16 codes
 * over the complete uint32 input domain. */
bool quantiva_rf_path_loss_fspl_q(uint32_t distance_m, uint32_t frequency_hz,
                            int32_t *loss_db_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RF_PATH_LOSS_FSPL_Q_H */


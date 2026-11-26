#ifndef QUANTIVA_API_ULTIMATE_GAIN_Q_H
#define QUANTIVA_API_ULTIMATE_GAIN_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Relay-feedback estimate Ku=4*h/(pi*A), Q16.16 amplitudes and result.
 * Returns false for null output, nonpositive amplitudes, or Q16.16 overflow.
 * On failure, *gain_q16_16 is unchanged. No floating point or heap is used. */
bool quantiva_ultimate_gain_q(int32_t relay_amplitude_q16_16,
                        int32_t process_amplitude_q16_16,
                        int32_t *gain_q16_16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ULTIMATE_GAIN_Q_H */


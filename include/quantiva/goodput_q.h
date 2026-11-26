#ifndef QUANTIVA_API_GOODPUT_Q_H
#define QUANTIVA_API_GOODPUT_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Compute unique delivered payload bytes per second as unsigned Q16.16:
 * round_even(payload_bytes * timer_hz * 65536 / elapsed_ticks).
 * elapsed_ticks and timer_hz must be nonzero. False on null output, invalid
 * denominator, or a result outside uint32; failure preserves *goodput_q16. */
bool quantiva_goodput_q(uint32_t payload_bytes, uint32_t elapsed_ticks,
                  uint32_t timer_hz, uint32_t *goodput_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_GOODPUT_Q_H */


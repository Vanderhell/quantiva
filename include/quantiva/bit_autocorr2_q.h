#ifndef QUANTIVA_API_BIT_AUTOCORR2_Q_H
#define QUANTIVA_API_BIT_AUTOCORR2_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Return the centered binary-sample autocorrelation at lag 2 in Q16.16.
 * Bits 0..31 are the sample sequence; the denominator uses the full 32-sample
 * variance even though only 30 lag pairs contribute. Rounded nearest-even.
 * Constant words and NULL output fail without modifying the output. */
bool quantiva_bit_autocorr2_q(uint32_t word, int32_t *autocorrelation_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_BIT_AUTOCORR2_Q_H */


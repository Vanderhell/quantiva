#ifndef QUANTIVA_API_BIT_AUTOCORR2_Q_H
#define QUANTIVA_API_BIT_AUTOCORR2_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



bool quantiva_bit_autocorr2_q(uint32_t word, int32_t *autocorrelation_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_BIT_AUTOCORR2_Q_H */


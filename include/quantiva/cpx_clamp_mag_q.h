#ifndef QUANTIVA_API_CPX_CLAMP_MAG_Q_H
#define QUANTIVA_API_CPX_CLAMP_MAG_Q_H

#include <stdbool.h>
#include <stdint.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Clamp a same-scale complex sample to max_magnitude using an upward-rounded
 * integer norm and truncating component rescale, ensuring the result stays
 * within the requested magnitude. NULL pointers fail unchanged; in-place use
 * is supported. */
bool quantiva_cpx_clamp_mag_q(const quantiva_cpx_q *input, uint32_t max_magnitude,
                        quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_CLAMP_MAG_Q_H */


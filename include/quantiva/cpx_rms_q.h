#ifndef QUANTIVA_API_CPX_RMS_Q_H
#define QUANTIVA_API_CPX_RMS_Q_H

#include <stdbool.h>
#include <stdint.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Rounded RMS complex magnitude over a nonempty same-scale block:
 * nearest-even sqrt(sum(real^2+imag^2)/count). Result is in raw component
 * units. Null/empty input fails without modifying *rms. */
bool quantiva_cpx_rms_q(const quantiva_cpx_q *samples, uint32_t count, uint32_t *rms);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_RMS_Q_H */


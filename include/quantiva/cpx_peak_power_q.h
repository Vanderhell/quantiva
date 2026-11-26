#ifndef QUANTIVA_API_CPX_PEAK_POWER_Q_H
#define QUANTIVA_API_CPX_PEAK_POWER_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Exact maximum real^2+imag^2 over a same-scale sample block. The raw power
 * uses twice the component fractional-bit count. Null/empty input fails
 * without modifying *peak_power. Caller owns and bounds the array. */
bool quantiva_cpx_peak_power_q(const quantiva_cpx_q *samples, size_t count,
                         uint64_t *peak_power);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_PEAK_POWER_Q_H */


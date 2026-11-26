#ifndef QUANTIVA_API_CPX_MAG2_Q_H
#define QUANTIVA_API_CPX_MAG2_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return round-nearest-even((real^2 + imag^2) / 2^f), f in 0..31. */
bool quantiva_cpx_mag2_q(const quantiva_cpx_q *value, unsigned fractional_bits,
                   uint32_t *magnitude_squared_q);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_MAG2_Q_H */


#ifndef QUANTIVA_API_CPX_RECIP_Q_H
#define QUANTIVA_API_CPX_RECIP_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the reciprocal in the input's same Q scale with nearest-even
 * rounding. fractional_bits must be 0..31. Zero input, invalid pointers or
 * scale, and unrepresentable output fail without modifying result. */
bool quantiva_cpx_recip_q(const quantiva_cpx_q *input, unsigned fractional_bits,
                    quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_RECIP_Q_H */


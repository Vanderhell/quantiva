#ifndef QUANTIVA_API_CPX_DOT_Q_H
#define QUANTIVA_API_CPX_DOT_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Hermitian product conj(a)*b; f is the common Q fractional-bit count. */
bool quantiva_cpx_dot_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_DOT_Q_H */


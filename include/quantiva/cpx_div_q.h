#ifndef QUANTIVA_API_CPX_DIV_Q_H
#define QUANTIVA_API_CPX_DIV_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Divide same-scale complex values; f is the common Q fractional-bit count. */
bool quantiva_cpx_div_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_DIV_Q_H */


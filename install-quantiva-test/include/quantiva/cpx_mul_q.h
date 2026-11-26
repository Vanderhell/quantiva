#ifndef QUANTIVA_API_CPX_MUL_Q_H
#define QUANTIVA_API_CPX_MUL_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Same-scale complex multiply; f is the shared Q fractional-bit count (0..31).
 * Round each exact component once to nearest-even. Failure preserves output. */
bool quantiva_cpx_mul_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b,
                  unsigned fractional_bits, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_MUL_Q_H */


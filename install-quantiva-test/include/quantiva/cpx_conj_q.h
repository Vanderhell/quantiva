#ifndef QUANTIVA_API_CPX_CONJ_Q_H
#define QUANTIVA_API_CPX_CONJ_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Exact conjugate; INT32_MIN imaginary component fails unchanged. Alias-safe. */
bool quantiva_cpx_conj_q(const quantiva_cpx_q *input, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_CONJ_Q_H */


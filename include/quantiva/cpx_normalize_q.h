#ifndef QUANTIVA_API_CPX_NORMALIZE_Q_H
#define QUANTIVA_API_CPX_NORMALIZE_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Normalize signed Q1.30 complex components. Zero input fails unchanged. */
bool quantiva_cpx_normalize_q(const quantiva_cpx_q *input, quantiva_cpx_q *output);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_NORMALIZE_Q_H */


#ifndef QUANTIVA_API_CPX_SUB_Q_H
#define QUANTIVA_API_CPX_SUB_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Exact componentwise subtraction; overflow/null fails without changing result.
 * Inputs and result may alias. Both operands must use the same Q scale. */
bool quantiva_cpx_sub_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_SUB_Q_H */


#ifndef QUANTIVA_API_CPX_ADD_Q_H
#define QUANTIVA_API_CPX_ADD_Q_H

#include <quantiva/cpx_q.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Two signed fixed-point components sharing the caller's implicit Q scale. */

/* Exact componentwise addition; overflow/null fails without changing result.
 * Inputs and result may alias. Both operands must use the same Q scale. */
bool quantiva_cpx_add_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_ADD_Q_H */


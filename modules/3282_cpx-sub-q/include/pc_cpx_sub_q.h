#ifndef PRIMITIVECORE_RM_CPX_SUB_Q_H
#define PRIMITIVECORE_RM_CPX_SUB_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Exact componentwise subtraction; overflow/null fails without changing result.
 * Inputs and result may alias. Both operands must use the same Q scale. */
bool pc_cpx_sub_q(const pc_cpx_q *a, const pc_cpx_q *b, pc_cpx_q *result);

#endif

#ifndef PRIMITIVECORE_RM_CPX_ADD_Q_H
#define PRIMITIVECORE_RM_CPX_ADD_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Two signed fixed-point components sharing the caller's implicit Q scale. */
typedef struct {
    int32_t real;
    int32_t imag;
} pc_cpx_q;

/* Exact componentwise addition; overflow/null fails without changing result.
 * Inputs and result may alias. Both operands must use the same Q scale. */
bool pc_cpx_add_q(const pc_cpx_q *a, const pc_cpx_q *b, pc_cpx_q *result);

#endif

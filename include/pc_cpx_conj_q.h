#ifndef PRIMITIVECORE_RM_CPX_CONJ_Q_H
#define PRIMITIVECORE_RM_CPX_CONJ_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Exact conjugate; INT32_MIN imaginary component fails unchanged. Alias-safe. */
bool pc_cpx_conj_q(const pc_cpx_q *input, pc_cpx_q *result);

#endif

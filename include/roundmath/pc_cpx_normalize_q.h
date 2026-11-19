#ifndef RM_CPX_NORMALIZE_Q_H
#define RM_CPX_NORMALIZE_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Normalize signed Q1.30 complex components. Zero input fails unchanged. */
bool pc_cpx_normalize_q(const pc_cpx_q *input, pc_cpx_q *output);

#endif

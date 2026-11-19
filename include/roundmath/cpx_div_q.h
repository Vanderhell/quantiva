#ifndef RM_CPX_DIV_Q_H
#define RM_CPX_DIV_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Divide same-scale complex values; f is the common Q fractional-bit count. */
bool pc_cpx_div_q(const pc_cpx_q *a, const pc_cpx_q *b,
                  unsigned fractional_bits, pc_cpx_q *result);

#endif

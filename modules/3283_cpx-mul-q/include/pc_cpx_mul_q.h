#ifndef PRIMITIVECORE_RM_CPX_MUL_Q_H
#define PRIMITIVECORE_RM_CPX_MUL_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Same-scale complex multiply; f is the shared Q fractional-bit count (0..31).
 * Round each exact component once to nearest-even. Failure preserves output. */
bool pc_cpx_mul_q(const pc_cpx_q *a, const pc_cpx_q *b,
                  unsigned fractional_bits, pc_cpx_q *result);

#endif

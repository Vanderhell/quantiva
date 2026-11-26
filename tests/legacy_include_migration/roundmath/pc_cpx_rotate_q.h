#ifndef RM_CPX_ROTATE_Q_H
#define RM_CPX_ROTATE_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Rotate same-scale int32 components CCW by unsigned Q0.32 turns. */
bool pc_cpx_rotate_q(const pc_cpx_q *input, uint32_t angle_turns_q0_32,
                     pc_cpx_q *output);

#endif

#ifndef RM_CPX_RECIP_Q_H
#define RM_CPX_RECIP_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

bool pc_cpx_recip_q(const pc_cpx_q *input, unsigned fractional_bits,
                    pc_cpx_q *result);

#endif

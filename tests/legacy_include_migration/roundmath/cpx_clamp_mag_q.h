#ifndef RM_CPX_CLAMP_MAG_Q_H
#define RM_CPX_CLAMP_MAG_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "roundmath/pc_cpx_q.h"

bool pc_cpx_clamp_mag_q(const pc_cpx_q *input, uint32_t max_magnitude,
                        pc_cpx_q *result);

#endif

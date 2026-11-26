#ifndef RM_CPX_MAG_Q_H
#define RM_CPX_MAG_Q_H
#include <stdbool.h>
#include <stdint.h>
#include "roundmath/pc_cpx_q.h"

bool pc_cpx_mag_q(const pc_cpx_q *value, uint32_t *magnitude_q);

#endif

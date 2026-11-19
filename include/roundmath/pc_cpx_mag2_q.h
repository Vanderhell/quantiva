#ifndef PRIMITIVECORE_RM_CPX_MAG2_Q_H
#define PRIMITIVECORE_RM_CPX_MAG2_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Return round-nearest-even((real^2 + imag^2) / 2^f), f in 0..31. */
bool pc_cpx_mag2_q(const pc_cpx_q *value, unsigned fractional_bits,
                   uint32_t *magnitude_squared_q);

#endif

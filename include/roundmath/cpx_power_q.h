#ifndef RM_CPX_POWER_Q_H
#define RM_CPX_POWER_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Nonnegative integer power; every internal product uses pc_cpx_mul_q's
 * nearest-even rounding. Failure leaves result unchanged. */
bool pc_cpx_power_q(const pc_cpx_q *base, uint32_t exponent,
                    unsigned fractional_bits, pc_cpx_q *result);

#endif

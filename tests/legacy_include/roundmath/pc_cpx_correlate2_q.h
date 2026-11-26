#ifndef RM_CPX_CORRELATE2_Q_H
#define RM_CPX_CORRELATE2_Q_H
#include <stdbool.h>
#include "roundmath/pc_cpx_q.h"

/* Exact two-term sum a[k]*conj(b[k]), rescaled and rounded once. */
bool pc_cpx_correlate2_q(const pc_cpx_q a[2], const pc_cpx_q b[2],
                         unsigned fractional_bits, pc_cpx_q *result);

#endif

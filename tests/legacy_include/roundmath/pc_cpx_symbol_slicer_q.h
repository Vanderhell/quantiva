#ifndef RM_CPX_SYMBOL_SLICER_Q_H
#define RM_CPX_SYMBOL_SLICER_Q_H

#include <stdbool.h>
#include <stddef.h>
#include "roundmath/pc_cpx_q.h"

/* Select the closest same-scale constellation entry by Euclidean distance.
 * Equal distances select the lowest index. Null/empty input fails without
 * modifying *selected_index. The caller owns the array and bounds count. */
bool pc_cpx_symbol_slicer_q(pc_cpx_q sample, const pc_cpx_q *constellation,
                            size_t count, size_t *selected_index);

#endif

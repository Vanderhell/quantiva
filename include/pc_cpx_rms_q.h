#ifndef RM_CPX_RMS_Q_H
#define RM_CPX_RMS_Q_H

#include <stdbool.h>
#include <stdint.h>
#include "roundmath/pc_cpx_q.h"

/* Rounded RMS complex magnitude over a nonempty same-scale block:
 * nearest-even sqrt(sum(real^2+imag^2)/count). Result is in raw component
 * units. Null/empty input fails without modifying *rms. */
bool pc_cpx_rms_q(const pc_cpx_q *samples, uint32_t count, uint32_t *rms);

#endif

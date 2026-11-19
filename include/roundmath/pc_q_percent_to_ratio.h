#ifndef RM_Q_PERCENT_TO_RATIO_H
#define RM_Q_PERCENT_TO_RATIO_H

#include <stdbool.h>
#include <stdint.h>

/* Convert same-scale signed Q percentage raw units to ratio raw units.
 * The Q binary scale cancels, so output is nearest-even(input / 100).
 * A null output pointer returns false; otherwise the result always fits. */
bool pc_q_percent_to_ratio(int64_t percent_raw, int64_t *ratio_raw);

#endif

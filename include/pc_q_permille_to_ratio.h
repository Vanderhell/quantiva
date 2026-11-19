#ifndef RM_Q_PERMILLE_TO_RATIO_H
#define RM_Q_PERMILLE_TO_RATIO_H

#include <stdbool.h>
#include <stdint.h>

/* Convert same-scale signed Q permille raw units to ratio raw units.
 * The Q scale cancels, so output is nearest-even(input / 1000).
 * A null output pointer returns false; otherwise the result always fits. */
bool pc_q_permille_to_ratio(int64_t permille_raw, int64_t *ratio_raw);

#endif

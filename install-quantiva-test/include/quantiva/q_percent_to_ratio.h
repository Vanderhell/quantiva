#ifndef QUANTIVA_API_Q_PERCENT_TO_RATIO_H
#define QUANTIVA_API_Q_PERCENT_TO_RATIO_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Convert same-scale signed Q percentage raw units to ratio raw units.
 * The Q binary scale cancels, so output is nearest-even(input / 100).
 * A null output pointer returns false; otherwise the result always fits. */
bool quantiva_q_percent_to_ratio(int64_t percent_raw, int64_t *ratio_raw);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_PERCENT_TO_RATIO_H */


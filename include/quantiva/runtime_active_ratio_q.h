#ifndef QUANTIVA_API_RUNTIME_ACTIVE_RATIO_Q_H
#define QUANTIVA_API_RUNTIME_ACTIVE_RATIO_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return active_ticks/total_ticks as unsigned Q16.16 in [0,65536],
 * nearest with ties to even. Require total_ticks>0 and active_ticks<=total_ticks.
 * Invalid input leaves *ratio_q16 unchanged. */
bool quantiva_runtime_active_ratio_q(uint64_t active_ticks, uint64_t total_ticks,
                               uint32_t *ratio_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RUNTIME_ACTIVE_RATIO_Q_H */


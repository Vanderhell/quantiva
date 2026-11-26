#ifndef QUANTIVA_API_ROOT_INTERVAL_WIDTH_Q_H
#define QUANTIVA_API_ROOT_INTERVAL_WIDTH_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Exact raw-coordinate width for ordered signed Q endpoints. */
bool quantiva_root_interval_width_q(int32_t lo_q, int32_t hi_q, uint32_t *width_q);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ROOT_INTERVAL_WIDTH_Q_H */


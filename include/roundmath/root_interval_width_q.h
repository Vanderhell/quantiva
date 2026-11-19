#ifndef RM_ROOT_INTERVAL_WIDTH_Q_H
#define RM_ROOT_INTERVAL_WIDTH_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Exact raw-coordinate width for ordered signed Q endpoints. */
bool pc_root_interval_width_q(int32_t lo_q, int32_t hi_q, uint32_t *width_q);
#endif

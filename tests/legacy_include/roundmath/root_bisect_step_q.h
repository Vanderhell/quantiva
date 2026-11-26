#ifndef RM_ROOT_BISECT_STEP_Q_H
#define RM_ROOT_BISECT_STEP_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t lo_q;
    int32_t hi_q;
    int32_t f_lo_q;
    int32_t f_hi_q;
} pc_root_bisect_state_q;

typedef enum {
    RM_ROOT_BISECT_CONTINUE = 0,
    RM_ROOT_BISECT_ROOT_FOUND = 1,
    RM_ROOT_BISECT_GRID_EXHAUSTED = 2
} pc_root_bisect_status_q;

/* Consume f(midpoint) for the lower midpoint of a continuous sign-changing
 * bracket. False on invalid bracket/null args; outputs unchanged on failure.
 * Caller chooses consistent Q scales and guarantees function continuity. */
bool pc_root_bisect_step_q(const pc_root_bisect_state_q *current,
                           int32_t f_mid_q,
                           pc_root_bisect_state_q *next,
                           pc_root_bisect_status_q *status);
#endif

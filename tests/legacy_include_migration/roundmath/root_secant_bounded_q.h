#ifndef RM_ROOT_SECANT_BOUNDED_Q_H
#define RM_ROOT_SECANT_BOUNDED_Q_H

#include <stdint.h>

typedef enum pc_root_secant_bounded_q_status {
    RM_ROOT_SECANT_BOUNDED_Q_SECANT_POINT = 0,
    RM_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK,
    RM_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO,
    RM_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI,
    RM_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED
} pc_root_secant_bounded_q_status;

/* Propose an integer secant coordinate. Returns 0 for invalid arguments;
 * on failure neither output is modified. */
int pc_root_secant_bounded_q(int32_t lo_q, int32_t hi_q,
                            int32_t f_lo_q, int32_t f_hi_q,
                            int32_t *x_next_q,
                            pc_root_secant_bounded_q_status *status);

#endif

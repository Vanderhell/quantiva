#ifndef RM_ROOT_NEWTON_BOUNDED_Q_H
#define RM_ROOT_NEWTON_BOUNDED_Q_H
#include <stdint.h>

typedef enum pc_root_newton_bounded_q_status {
    RM_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT = 0,
    RM_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK,
    RM_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND,
    RM_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED
} pc_root_newton_bounded_q_status;

/* y and x use the same Q scale; derivative_q represents dy/dx in that Q
 * scale. q_bits must be 0..31. Invalid calls preserve outputs. */
int pc_root_newton_bounded_q(int32_t lo_q, int32_t hi_q,
                            int32_t x_q, int32_t f_q, int32_t derivative_q,
                            uint8_t q_bits, int32_t *next_q,
                            pc_root_newton_bounded_q_status *status);
#endif

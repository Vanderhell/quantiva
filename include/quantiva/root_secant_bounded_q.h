#ifndef QUANTIVA_API_ROOT_SECANT_BOUNDED_Q_H
#define QUANTIVA_API_ROOT_SECANT_BOUNDED_Q_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



typedef enum quantiva_root_secant_bounded_q_status {
    QUANTIVA_ROOT_SECANT_BOUNDED_Q_SECANT_POINT = 0,
    QUANTIVA_ROOT_SECANT_BOUNDED_Q_MIDPOINT_FALLBACK,
    QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_LO,
    QUANTIVA_ROOT_SECANT_BOUNDED_Q_ROOT_AT_HI,
    QUANTIVA_ROOT_SECANT_BOUNDED_Q_GRID_EXHAUSTED
} quantiva_root_secant_bounded_q_status;

/* Propose an integer secant coordinate. Returns 0 for invalid arguments;
 * on failure neither output is modified. */
int quantiva_root_secant_bounded_q(int32_t lo_q, int32_t hi_q,
                            int32_t f_lo_q, int32_t f_hi_q,
                            int32_t *x_next_q,
                            quantiva_root_secant_bounded_q_status *status);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ROOT_SECANT_BOUNDED_Q_H */


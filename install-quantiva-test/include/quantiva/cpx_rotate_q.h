#ifndef QUANTIVA_API_CPX_ROTATE_Q_H
#define QUANTIVA_API_CPX_ROTATE_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Rotate same-scale int32 components CCW by unsigned Q0.32 turns. */
bool quantiva_cpx_rotate_q(const quantiva_cpx_q *input, uint32_t angle_turns_q0_32,
                     quantiva_cpx_q *output);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_ROTATE_Q_H */


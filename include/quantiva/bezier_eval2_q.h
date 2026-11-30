#ifndef QUANTIVA_API_BEZIER_EVAL2_Q_H
#define QUANTIVA_API_BEZIER_EVAL2_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Evaluate a quadratic Bezier curve with int16 control values and t in Q0.16
 * [0,65536]. The polynomial is evaluated in widened integer arithmetic and
 * rounded to nearest, ties to even. NULL output or out-of-range t fails
 * without modifying *out. */
bool quantiva_bezier_eval2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t_q0_16,int16_t*out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_BEZIER_EVAL2_Q_H */


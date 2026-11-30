#ifndef QUANTIVA_API_BEZIER_EVAL3_Q_H
#define QUANTIVA_API_BEZIER_EVAL3_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Evaluate a cubic Bezier curve with int16 control values and t in Q0.16
 * [0,65536], using de Casteljau interpolation. Each interpolation rounds to
 * nearest, ties to even; this is a staged fixed-point evaluation, not one
 * final rounding of the exact cubic polynomial. Invalid t or NULL output
 * fails without modifying *out. */
bool quantiva_bezier_eval3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int16_t*out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_BEZIER_EVAL3_Q_H */


#ifndef QUANTIVA_API_SECANT_STEP_Q_H
#define QUANTIVA_API_SECANT_STEP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the secant proposal from Q15 endpoints/residuals, rounded to
 * nearest-even. The int32_t result can represent extrapolated coordinates.
 * Equal residuals, NULL output, or overflow fail without writing output. */
bool quantiva_secant_step_q(int16_t x0_q15,int16_t f0_q15,int16_t x1_q15,int16_t f1_q15,int32_t*out_x_q15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SECANT_STEP_Q_H */


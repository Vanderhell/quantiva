#ifndef QUANTIVA_API_NEWTON_STEP_Q_H
#define QUANTIVA_API_NEWTON_STEP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_newton_step_q(int32_t x_q16,int32_t fx_q16,int32_t dfx_q16,int32_t*out_x_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_NEWTON_STEP_Q_H */


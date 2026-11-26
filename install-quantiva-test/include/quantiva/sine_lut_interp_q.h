#ifndef QUANTIVA_API_SINE_LUT_INTERP_Q_H
#define QUANTIVA_API_SINE_LUT_INTERP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SINE_LUT_INTERP_Q_H */


#ifndef QUANTIVA_API_INTERP_EXTRAPOLATE_Q_H
#define QUANTIVA_API_INTERP_EXTRAPOLATE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_interp_extrapolate_q(int16_t y0_q15,int16_t y1_q15,int32_t t_q16,int32_t*out_q15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_INTERP_EXTRAPOLATE_Q_H */


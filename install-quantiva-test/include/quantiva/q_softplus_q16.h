#ifndef QUANTIVA_API_Q_SOFTPLUS_Q16_H
#define QUANTIVA_API_Q_SOFTPLUS_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 softplus log(1+exp(x)), x in [-8,8], <=1 output LSB. */
bool quantiva_q_softplus_q16(int32_t x, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_SOFTPLUS_Q16_H */


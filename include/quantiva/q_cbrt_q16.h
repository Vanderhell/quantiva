#ifndef QUANTIVA_API_Q_CBRT_Q16_H
#define QUANTIVA_API_Q_CBRT_Q16_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Signed Q16.16 cube root, nearest-even. Every int32 input is valid. */
int32_t quantiva_q_cbrt_q16(int32_t x);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_CBRT_Q16_H */


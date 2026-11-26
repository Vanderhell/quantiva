#ifndef QUANTIVA_API_Q_ERF_APPROX_Q16_H
#define QUANTIVA_API_Q_ERF_APPROX_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 erf approximation on [-1,1], maximum error <= 1 output LSB. */
bool quantiva_q_erf_approx_q16(int32_t x, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_ERF_APPROX_Q16_H */


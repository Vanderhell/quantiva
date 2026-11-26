#ifndef RM_Q_ERF_APPROX_Q16_H
#define RM_Q_ERF_APPROX_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 erf approximation on [-1,1], maximum error <= 1 output LSB. */
bool pc_q_erf_approx_q16(int32_t x, int32_t *out);
#endif

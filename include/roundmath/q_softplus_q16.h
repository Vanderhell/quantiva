#ifndef RM_Q_SOFTPLUS_Q16_H
#define RM_Q_SOFTPLUS_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 softplus log(1+exp(x)), x in [-8,8], <=1 output LSB. */
bool pc_q_softplus_q16(int32_t x, int32_t *out);
#endif

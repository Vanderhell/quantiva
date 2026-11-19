#ifndef RM_Q_INV_SIGMOID_Q0_16_H
#define RM_Q_INV_SIGMOID_Q0_16_H
#include <stdbool.h>
#include <stdint.h>
/* Q0.16 p=1..65535 to Q16.16 logit, nearest-even, <=1 output LSB. */
bool pc_q_inv_sigmoid_q0_16(uint16_t p, int32_t *logit);
#endif

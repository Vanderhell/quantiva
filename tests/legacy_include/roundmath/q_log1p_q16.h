#ifndef RM_Q_LOG1P_Q16_H
#define RM_Q_LOG1P_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 log(1+x), nearest-even approximation within one output LSB; x in [-0.5,1]. */
bool pc_q_log1p_q16(int32_t x, int32_t *out);
#endif

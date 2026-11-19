#ifndef RM_Q_CBRT_Q16_H
#define RM_Q_CBRT_Q16_H
#include <stdint.h>
/* Signed Q16.16 cube root, nearest-even. Every int32 input is valid. */
int32_t pc_q_cbrt_q16(int32_t x);
#endif

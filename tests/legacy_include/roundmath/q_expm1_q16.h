#ifndef RM_Q_EXPM1_Q16_H
#define RM_Q_EXPM1_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 exp(x)-1, nearest-even; accepts x in [-1,0.5], preserves output on failure. */
bool pc_q_expm1_q16(int32_t x, int32_t *out);
#endif

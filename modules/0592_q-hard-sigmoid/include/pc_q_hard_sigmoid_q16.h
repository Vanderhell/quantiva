#ifndef RM_Q_HARD_SIGMOID_Q16_H
#define RM_Q_HARD_SIGMOID_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 hard sigmoid clamp(round_even(x/6)+0.5, 0, 1). */
bool pc_q_hard_sigmoid_q16(int32_t x, int32_t *out);
#endif

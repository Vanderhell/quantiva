#ifndef RM_Q_TO_I32_ROUND_H
#define RM_Q_TO_I32_ROUND_H
#include <stdbool.h>
#include <stdint.h>
/* Convert signed int32 Q raw value to integer, nearest-even; f is 0..31. */
bool pc_q_to_i32_round(int32_t raw, unsigned fractional_bits, int32_t *integer);
#endif

#ifndef RM_RATIO_TO_Q_H
#define RM_RATIO_TO_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_ratio_to_q(uint32_t numerator, uint32_t denominator,
                   unsigned fractional_bits, uint32_t *q_value);
#endif

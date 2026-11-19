#ifndef RM_RATIO_FROM_Q_H
#define RM_RATIO_FROM_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_ratio_from_q(uint32_t q_value, unsigned fractional_bits,
                     uint32_t *numerator, uint64_t *denominator);
#endif

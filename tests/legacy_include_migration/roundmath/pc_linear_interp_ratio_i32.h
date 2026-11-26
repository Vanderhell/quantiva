#ifndef RM_LINEAR_INTERP_RATIO_I32_H
#define RM_LINEAR_INTERP_RATIO_I32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_linear_interp_ratio_i32(int32_t a, int32_t b, uint32_t numerator,
                                uint32_t denominator, int32_t *result);
#endif

#ifndef RM_NEAREST_POWER_RATIO_U32_H
#define RM_NEAREST_POWER_RATIO_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Select exponent k minimizing |log2(numerator/denominator)-k|. */
bool pc_nearest_power_ratio_u32(uint32_t numerator, uint32_t denominator,
                                int8_t *exponent);
#endif

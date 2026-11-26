#ifndef QUANTIVA_API_NEAREST_POWER_RATIO_U32_H
#define QUANTIVA_API_NEAREST_POWER_RATIO_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Select exponent k minimizing |log2(numerator/denominator)-k|. */
bool quantiva_nearest_power_ratio_u32(uint32_t numerator, uint32_t denominator,
                                int8_t *exponent);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_NEAREST_POWER_RATIO_U32_H */


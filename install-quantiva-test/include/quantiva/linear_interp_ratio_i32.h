#ifndef QUANTIVA_API_LINEAR_INTERP_RATIO_I32_H
#define QUANTIVA_API_LINEAR_INTERP_RATIO_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_linear_interp_ratio_i32(int32_t a, int32_t b, uint32_t numerator,
                                uint32_t denominator, int32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_LINEAR_INTERP_RATIO_I32_H */


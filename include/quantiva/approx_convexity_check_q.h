#ifndef QUANTIVA_API_APPROX_CONVEXITY_CHECK_Q_H
#define QUANTIVA_API_APPROX_CONVEXITY_CHECK_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* True when adjacent first differences are nondecreasing (discrete convexity).
 * Duplicates are allowed. Null is valid only for count==0; count<=1 is convex. */
bool quantiva_approx_convexity_check_q(const int32_t *values, size_t count);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_APPROX_CONVEXITY_CHECK_Q_H */


#ifndef QUANTIVA_API_Q64_RECIPROCAL_H
#define QUANTIVA_API_Q64_RECIPROCAL_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Same-scale signed Q reciprocal; F is 0..63. Round nearest-even.
 * Reject zero, invalid F, null result or int64 overflow; preserve result. */
bool quantiva_q64_reciprocal(int64_t raw, unsigned fractional_bits, int64_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q64_RECIPROCAL_H */


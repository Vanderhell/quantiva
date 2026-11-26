#ifndef RM_Q64_SQRT_H
#define RM_Q64_SQRT_H
#include <stdbool.h>
#include <stdint.h>
/* Same-scale signed Q sqrt: nearest integer to sqrt(raw/2^f)*2^f.
 * Reject negative raw, f>63 or null result; failure preserves *result. */
bool pc_q64_sqrt(int64_t raw, unsigned fractional_bits, int64_t *result);
#endif

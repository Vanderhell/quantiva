#ifndef QUANTIVA_API_APPROX_RELATIVE_ERROR_Q_H
#define QUANTIVA_API_APPROX_RELATIVE_ERROR_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t numerator;
    uint32_t denominator;
} quantiva_approx_relative_error_q_result;
/* Exact maximum |approx-reference|/|reference| over same-scale int32 arrays.
 * Reference entries must be nonzero; count is 1..65536. */
bool quantiva_approx_relative_error_q(const int32_t *reference, const int32_t *approximation,
                                size_t count, quantiva_approx_relative_error_q_result *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_APPROX_RELATIVE_ERROR_Q_H */


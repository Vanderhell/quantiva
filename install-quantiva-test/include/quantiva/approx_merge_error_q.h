#ifndef QUANTIVA_API_APPROX_MERGE_ERROR_Q_H
#define QUANTIVA_API_APPROX_MERGE_ERROR_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint64_t numerator;
    uint32_t denominator;
} quantiva_approx_merge_error_q_result;
/* Exact maximum sampled absolute deviation from the chord joining endpoints.
 * x positions are strictly increasing uint16 values; count is 2..256. */
bool quantiva_approx_merge_error_q(const uint16_t *x, const int32_t *y, size_t count,
                             quantiva_approx_merge_error_q_result *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_APPROX_MERGE_ERROR_Q_H */


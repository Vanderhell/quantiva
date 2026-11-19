#ifndef RM_APPROX_MERGE_ERROR_Q_H
#define RM_APPROX_MERGE_ERROR_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {
    uint64_t numerator;
    uint32_t denominator;
} pc_approx_merge_error_q_result;
/* Exact maximum sampled absolute deviation from the chord joining endpoints.
 * x positions are strictly increasing uint16 values; count is 2..256. */
bool pc_approx_merge_error_q(const uint16_t *x, const int32_t *y, size_t count,
                             pc_approx_merge_error_q_result *result);
#endif

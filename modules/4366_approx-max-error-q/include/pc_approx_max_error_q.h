#ifndef RM_APPROX_MAX_ERROR_Q_H
#define RM_APPROX_MAX_ERROR_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Maximum absolute raw-Q difference between two nonempty sample blocks, count<=65536.
 * Both arrays use the same fractional scale. Failure preserves *max_error. */
bool pc_approx_max_error_q(const int32_t *reference, const int32_t *approximation,
                           size_t count, uint32_t *max_error);
#endif

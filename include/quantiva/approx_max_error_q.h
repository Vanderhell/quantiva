#ifndef QUANTIVA_API_APPROX_MAX_ERROR_Q_H
#define QUANTIVA_API_APPROX_MAX_ERROR_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum absolute raw-Q difference between two nonempty sample blocks, count<=65536.
 * Both arrays use the same fractional scale. Failure preserves *max_error. */
bool quantiva_approx_max_error_q(const int32_t *reference, const int32_t *approximation,
                           size_t count, uint32_t *max_error);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_APPROX_MAX_ERROR_Q_H */


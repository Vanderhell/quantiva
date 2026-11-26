#ifndef QUANTIVA_API_APPROX_RMS_ERROR_Q_H
#define QUANTIVA_API_APPROX_RMS_ERROR_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rounded RMS raw-Q error for two int16 blocks sharing one Q scale.
 * Count is 1..65536; nearest integer ties-to-even. Failure preserves output. */
bool quantiva_approx_rms_error_q(const int16_t *reference, const int16_t *approximation,
                           size_t count, uint32_t *rms_error);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_APPROX_RMS_ERROR_Q_H */


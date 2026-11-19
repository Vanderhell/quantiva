#ifndef RM_APPROX_RMS_ERROR_Q_H
#define RM_APPROX_RMS_ERROR_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Rounded RMS raw-Q error for two int16 blocks sharing one Q scale.
 * Count is 1..65536; nearest integer ties-to-even. Failure preserves output. */
bool pc_approx_rms_error_q(const int16_t *reference, const int16_t *approximation,
                           size_t count, uint32_t *rms_error);
#endif

#ifndef QUANTIVA_API_ABS_I64_SAFE_U64_H
#define QUANTIVA_API_ABS_I64_SAFE_U64_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the exact unsigned magnitude of any int64, including INT64_MIN. */
uint64_t quantiva_abs_i64_safe_u64(int64_t value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ABS_I64_SAFE_U64_H */


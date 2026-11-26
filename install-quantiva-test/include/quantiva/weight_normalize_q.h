#ifndef QUANTIVA_API_WEIGHT_NORMALIZE_Q_H
#define QUANTIVA_API_WEIGHT_NORMALIZE_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Normalize 1..32 weights to Q16.16 summing exactly 65536. Input/output may
 * be exactly aliased; partial overlap is not supported. */
bool quantiva_weight_normalize_q(const uint32_t *weights,size_t count,uint32_t *normalized);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_WEIGHT_NORMALIZE_Q_H */


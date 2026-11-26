#ifndef QUANTIVA_API_NORM_LINF_H
#define QUANTIVA_API_NORM_LINF_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_q_norm_linf_i32_experiment(const int32_t *values,size_t count,uint32_t *norm);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_NORM_LINF_H */


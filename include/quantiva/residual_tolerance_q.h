#ifndef QUANTIVA_API_RESIDUAL_TOLERANCE_Q_H
#define QUANTIVA_API_RESIDUAL_TOLERANCE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_residual_tolerance_q(int32_t residual_q15,uint32_t tolerance_q15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RESIDUAL_TOLERANCE_Q_H */


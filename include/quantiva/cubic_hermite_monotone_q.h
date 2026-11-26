#ifndef QUANTIVA_API_CUBIC_HERMITE_MONOTONE_Q_H
#define QUANTIVA_API_CUBIC_HERMITE_MONOTONE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_cubic_hermite_monotone_q(int16_t y0_q15, int16_t y1_q15,
                                 int32_t tangent0_q15, int32_t tangent1_q15,
                                 uint32_t t_q0_16, int16_t *value_q15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CUBIC_HERMITE_MONOTONE_Q_H */


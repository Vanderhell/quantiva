#ifndef QUANTIVA_API_RATIO_TO_Q_H
#define QUANTIVA_API_RATIO_TO_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_ratio_to_q(uint32_t numerator, uint32_t denominator,
                   unsigned fractional_bits, uint32_t *q_value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RATIO_TO_Q_H */


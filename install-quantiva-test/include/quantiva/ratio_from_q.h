#ifndef QUANTIVA_API_RATIO_FROM_Q_H
#define QUANTIVA_API_RATIO_FROM_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_ratio_from_q(uint32_t q_value, unsigned fractional_bits,
                     uint32_t *numerator, uint64_t *denominator);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_RATIO_FROM_Q_H */


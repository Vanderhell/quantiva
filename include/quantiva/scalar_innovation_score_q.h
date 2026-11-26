#ifndef QUANTIVA_API_SCALAR_INNOVATION_SCORE_Q_H
#define QUANTIVA_API_SCALAR_INNOVATION_SCORE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Scalar H=1 NIS score, Q16.16 raw in uint64_t. */
bool quantiva_scalar_innovation_score_q(int32_t predicted_q16_16,
                                  int32_t measurement_q16_16,
                                  int32_t prior_variance_q16_16,
                                  int32_t measurement_variance_q16_16,
                                  uint64_t *nis_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SCALAR_INNOVATION_SCORE_Q_H */


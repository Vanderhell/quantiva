#ifndef RM_SCALAR_INNOVATION_SCORE_Q_H
#define RM_SCALAR_INNOVATION_SCORE_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Scalar H=1 NIS score, Q16.16 raw in uint64_t. */
bool pc_scalar_innovation_score_q(int32_t predicted_q16_16,
                                  int32_t measurement_q16_16,
                                  int32_t prior_variance_q16_16,
                                  int32_t measurement_variance_q16_16,
                                  uint64_t *nis_q16_16);
#endif

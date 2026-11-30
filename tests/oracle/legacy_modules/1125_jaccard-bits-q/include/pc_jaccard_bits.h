#ifndef RM_JACCARD_BITS_EXPERIMENT_H
#define RM_JACCARD_BITS_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_jaccard_bits_q_experiment(uint32_t a, uint32_t b, unsigned bit_count,
                                  uint32_t *score_q16);
#endif

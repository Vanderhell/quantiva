#ifndef QUANTIVA_API_JACCARD_BITS_H
#define QUANTIVA_API_JACCARD_BITS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_jaccard_bits_q_experiment(uint32_t a, uint32_t b, unsigned bit_count,
                                  uint32_t *score_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_JACCARD_BITS_H */


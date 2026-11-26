#ifndef QUANTIVA_API_SURPRISAL_Q_H
#define QUANTIVA_API_SURPRISAL_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_surprisal_q(uint32_t probability_q16, uint32_t *surprisal_q16);
bool quantiva_surprisal_q_experiment(uint32_t probability_q16, uint32_t *surprisal_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SURPRISAL_Q_H */


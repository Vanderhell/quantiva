#ifndef PC_COLLECTION2_SURPRISAL_Q_H
#define PC_COLLECTION2_SURPRISAL_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_surprisal_q(uint32_t probability_q16, uint32_t *surprisal_q16);
bool pc_surprisal_q_experiment(uint32_t probability_q16, uint32_t *surprisal_q16);
#endif

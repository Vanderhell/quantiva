#include "roundmath/pc_surprisal_q.h"

bool pc_surprisal_q(uint32_t probability_q16, uint32_t *surprisal_q16)
{
    return pc_surprisal_q_experiment(probability_q16, surprisal_q16);
}

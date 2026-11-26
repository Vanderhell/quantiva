#ifndef RM_GEOMETRIC_CDF_Q_H
#define RM_GEOMETRIC_CDF_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 CDF P(first success within k+1 trials)=1-(1-p)^(k+1). */
bool pc_geometric_cdf_q(uint32_t probability_q16,uint32_t failures,uint32_t *cdf_q16);
#endif

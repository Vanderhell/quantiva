#ifndef RM_GEOMETRIC_PMF_Q_H
#define RM_GEOMETRIC_PMF_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 geometric mass p*(1-p)^k for k failures before first success. */
bool pc_geometric_pmf_q(uint32_t probability_q16,uint32_t failures,uint32_t *mass_q16);
#endif

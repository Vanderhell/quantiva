#ifndef QUANTIVA_API_GEOMETRIC_PMF_Q_H
#define QUANTIVA_API_GEOMETRIC_PMF_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 geometric mass p*(1-p)^k for k failures before first success. */
bool quantiva_geometric_pmf_q(uint32_t probability_q16,uint32_t failures,uint32_t *mass_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_GEOMETRIC_PMF_Q_H */


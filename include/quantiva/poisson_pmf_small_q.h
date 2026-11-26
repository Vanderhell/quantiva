#ifndef QUANTIVA_API_POISSON_PMF_SMALL_Q_H
#define QUANTIVA_API_POISSON_PMF_SMALL_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Poisson PMF exp(-lambda)*lambda^k/k!, Q16.16 lambda in [0,1], k<=16. */
bool quantiva_poisson_pmf_small_q(uint32_t lambda_q16,uint32_t k,uint32_t *mass_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_POISSON_PMF_SMALL_Q_H */


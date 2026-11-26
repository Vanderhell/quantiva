#ifndef QUANTIVA_API_GEOMETRIC_CDF_Q_H
#define QUANTIVA_API_GEOMETRIC_CDF_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 CDF P(first success within k+1 trials)=1-(1-p)^(k+1). */
bool quantiva_geometric_cdf_q(uint32_t probability_q16,uint32_t failures,uint32_t *cdf_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_GEOMETRIC_CDF_Q_H */


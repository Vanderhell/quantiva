#ifndef QUANTIVA_API_Q_LORENTZIAN_Q16_H
#define QUANTIVA_API_Q_LORENTZIAN_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Standard Cauchy density 1/(pi*(1+z^2)); Q16.16 z in [-4,4]. */
bool quantiva_q_lorentzian_q16(int32_t z, int32_t *density);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_LORENTZIAN_Q16_H */


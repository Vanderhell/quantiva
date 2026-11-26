#ifndef QUANTIVA_API_Q_GAUSSIAN_Q16_H
#define QUANTIVA_API_Q_GAUSSIAN_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Standard-normal density phi(z) for Q16.16 z in [-4,4], <=1 output LSB. */
bool quantiva_q_gaussian_q16(int32_t z, int32_t *density);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_GAUSSIAN_Q16_H */


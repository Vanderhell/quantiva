#ifndef RM_Q_LORENTZIAN_Q16_H
#define RM_Q_LORENTZIAN_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Standard Cauchy density 1/(pi*(1+z^2)); Q16.16 z in [-4,4]. */
bool pc_q_lorentzian_q16(int32_t z, int32_t *density);
#endif

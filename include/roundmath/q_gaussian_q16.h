#ifndef RM_Q_GAUSSIAN_Q16_H
#define RM_Q_GAUSSIAN_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Standard-normal density phi(z) for Q16.16 z in [-4,4], <=1 output LSB. */
bool pc_q_gaussian_q16(int32_t z, int32_t *density);
#endif

#ifndef RM_NEWTON_INTERP2_Q_H
#define RM_NEWTON_INTERP2_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_newton_interp2_q(int16_t c0_q15,int16_t c1_q15,int16_t c2_q15,
                         uint32_t t_q0_16,int16_t *out_q15);
#endif

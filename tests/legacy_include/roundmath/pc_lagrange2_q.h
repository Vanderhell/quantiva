#ifndef RM_LAGRANGE2_Q_H
#define RM_LAGRANGE2_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_lagrange2_q(int16_t y_minus1_q15,int16_t y0_q15,int16_t y1_q15,
                    uint32_t t_q0_16,int16_t *out_q15);
#endif

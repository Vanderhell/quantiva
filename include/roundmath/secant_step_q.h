#ifndef RM_SECANT_STEP_Q_H
#define RM_SECANT_STEP_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_secant_step_q(int16_t x0_q15,int16_t f0_q15,int16_t x1_q15,int16_t f1_q15,int32_t*out_x_q15);
#endif

#ifndef RM_NEWTON_STEP_Q_H
#define RM_NEWTON_STEP_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_newton_step_q(int32_t x_q16,int32_t fx_q16,int32_t dfx_q16,int32_t*out_x_q16);
#endif

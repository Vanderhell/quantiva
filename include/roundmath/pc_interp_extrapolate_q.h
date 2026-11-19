#ifndef RM_INTERP_EXTRAPOLATE_Q_H
#define RM_INTERP_EXTRAPOLATE_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_interp_extrapolate_q(int16_t y0_q15,int16_t y1_q15,int32_t t_q16,int32_t*out_q15);
#endif

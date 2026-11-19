#ifndef RM_BEZIER_EVAL2_Q_H
#define RM_BEZIER_EVAL2_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_bezier_eval2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t_q0_16,int16_t*out);
#endif

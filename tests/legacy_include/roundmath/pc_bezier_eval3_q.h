#ifndef RM_BEZIER_EVAL3_Q_H
#define RM_BEZIER_EVAL3_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_bezier_eval3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int16_t*out);
#endif

#ifndef RM_POLY_DERIVATIVE_EVAL_Q_H
#define RM_POLY_DERIVATIVE_EVAL_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_poly_derivative_eval_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int32_t*out_q15);
#endif

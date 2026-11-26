#ifndef RM_CHEBYSHEV_EVAL_Q_H
#define RM_CHEBYSHEV_EVAL_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_chebyshev_eval_q(const int16_t *coeff_q15,size_t count,int32_t x_q15,int32_t *out_q15);
#endif

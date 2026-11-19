#ifndef RM_RATIONAL_EVAL_Q_H
#define RM_RATIONAL_EVAL_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_rational_eval_q(const int16_t *num,size_t num_count,const int16_t *den,size_t den_count,int32_t x_q15,int16_t *out_q15);
#endif

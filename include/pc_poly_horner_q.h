#ifndef RM_POLY_HORNER_Q_H
#define RM_POLY_HORNER_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_poly_horner_q(const int16_t *coeff_q15,size_t count,uint32_t t_q0_16,int16_t*out_q15);
#endif

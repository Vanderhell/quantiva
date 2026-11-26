#ifndef RM_SOFTCLIP_Q_EXPERIMENT_H
#define RM_SOFTCLIP_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Rational softsign y=x/(1+|x|), Q frac_bits=1..30, nearest-even output. */
bool pc_softclip_q_experiment(int32_t raw,unsigned frac_bits,int32_t *out);
#endif

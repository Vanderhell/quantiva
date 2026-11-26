#ifndef QUANTIVA_API_SOFTCLIP_Q_H
#define QUANTIVA_API_SOFTCLIP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rational softsign y=x/(1+|x|), Q frac_bits=1..30, nearest-even output. */
bool quantiva_softclip_q_experiment(int32_t raw,unsigned frac_bits,int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SOFTCLIP_Q_H */


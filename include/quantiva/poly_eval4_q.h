#ifndef QUANTIVA_API_POLY_EVAL4_Q_H
#define QUANTIVA_API_POLY_EVAL4_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_poly_eval4_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,int16_t c4,uint32_t t,int16_t*out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_POLY_EVAL4_Q_H */


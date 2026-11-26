#ifndef QUANTIVA_API_LAGRANGE2_Q_H
#define QUANTIVA_API_LAGRANGE2_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_lagrange2_q(int16_t y_minus1_q15,int16_t y0_q15,int16_t y1_q15,
                    uint32_t t_q0_16,int16_t *out_q15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_LAGRANGE2_Q_H */


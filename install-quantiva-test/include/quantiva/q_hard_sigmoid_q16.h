#ifndef QUANTIVA_API_Q_HARD_SIGMOID_Q16_H
#define QUANTIVA_API_Q_HARD_SIGMOID_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 hard sigmoid clamp(round_even(x/6)+0.5, 0, 1). */
bool quantiva_q_hard_sigmoid_q16(int32_t x, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_HARD_SIGMOID_Q16_H */


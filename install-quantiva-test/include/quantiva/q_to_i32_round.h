#ifndef QUANTIVA_API_Q_TO_I32_ROUND_H
#define QUANTIVA_API_Q_TO_I32_ROUND_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert signed int32 Q raw value to integer, nearest-even; f is 0..31. */
bool quantiva_q_to_i32_round(int32_t raw, unsigned fractional_bits, int32_t *integer);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_TO_I32_ROUND_H */


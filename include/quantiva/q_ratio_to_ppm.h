#ifndef QUANTIVA_API_Q_RATIO_TO_PPM_H
#define QUANTIVA_API_Q_RATIO_TO_PPM_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* int32 QF ratio to signed integer ppm, nearest-even, F in 0..31. */
bool quantiva_q_ratio_to_ppm(int32_t ratio_raw, unsigned fractional_bits, int64_t *ppm);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_RATIO_TO_PPM_H */


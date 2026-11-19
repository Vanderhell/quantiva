#ifndef RM_Q_RATIO_TO_PPM_H
#define RM_Q_RATIO_TO_PPM_H
#include <stdbool.h>
#include <stdint.h>
/* int32 QF ratio to signed integer ppm, nearest-even, F in 0..31. */
bool pc_q_ratio_to_ppm(int32_t ratio_raw, unsigned fractional_bits, int64_t *ppm);
#endif

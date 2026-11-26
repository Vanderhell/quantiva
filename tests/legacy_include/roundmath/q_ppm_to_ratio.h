#ifndef RM_Q_PPM_TO_RATIO_H
#define RM_Q_PPM_TO_RATIO_H
#include <stdbool.h>
#include <stdint.h>
/* Same binary scale for input ppm and output ratio; nearest-even / 1000000. */
bool pc_q_ppm_to_ratio(int64_t ppm_raw, int64_t *ratio_raw);
#endif

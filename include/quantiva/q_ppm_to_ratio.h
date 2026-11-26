#ifndef QUANTIVA_API_Q_PPM_TO_RATIO_H
#define QUANTIVA_API_Q_PPM_TO_RATIO_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Same binary scale for input ppm and output ratio; nearest-even / 1000000. */
bool quantiva_q_ppm_to_ratio(int64_t ppm_raw, int64_t *ratio_raw);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_PPM_TO_RATIO_H */


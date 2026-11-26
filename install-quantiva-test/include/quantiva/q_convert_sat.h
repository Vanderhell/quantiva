#ifndef QUANTIVA_API_Q_CONVERT_SAT_H
#define QUANTIVA_API_Q_CONVERT_SAT_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Rescale int32 Q raw value; nearest-even downscale, saturate upscale. */
bool quantiva_q_convert_sat(int32_t raw,unsigned source_frac_bits,unsigned dest_frac_bits,int32_t *converted);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_CONVERT_SAT_H */


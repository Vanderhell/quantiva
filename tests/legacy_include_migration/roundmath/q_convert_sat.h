#ifndef RM_Q_CONVERT_SAT_H
#define RM_Q_CONVERT_SAT_H
#include <stdbool.h>
#include <stdint.h>
/* Rescale int32 Q raw value; nearest-even downscale, saturate upscale. */
bool pc_q_convert_sat(int32_t raw,unsigned source_frac_bits,unsigned dest_frac_bits,int32_t *converted);
#endif

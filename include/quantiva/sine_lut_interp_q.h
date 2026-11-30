#ifndef QUANTIVA_API_SINE_LUT_INTERP_Q_H
#define QUANTIVA_API_SINE_LUT_INTERP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Periodically interpolate count uniformly sampled signed values at a Q0.32 turn phase.
 * The input table must contain count values and count must be nonzero.
 * The phase maps to position = phase * count / 2^32; interpolation wraps
 * from the final entry to the first. Results round to nearest, ties-to-even.
 * NULL pointers and count == 0 fail without modifying *value. */
bool quantiva_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SINE_LUT_INTERP_Q_H */


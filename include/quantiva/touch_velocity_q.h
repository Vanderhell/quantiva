#ifndef QUANTIVA_API_TOUCH_VELOCITY_Q_H
#define QUANTIVA_API_TOUCH_VELOCITY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Estimate 2D Q16.16 position velocity in Q16.16 units/second.
 * Elapsed microseconds are modulo 2^32; the real interval must be < one wrap.
 * False for zero elapsed, null/aliased outputs, or int32 output overflow;
 * failure leaves both outputs unchanged. */
bool quantiva_touch_velocity_q(int32_t start_x_q16_16, int32_t start_y_q16_16,
                         int32_t current_x_q16_16, int32_t current_y_q16_16,
                         uint32_t start_time_us, uint32_t now_us,
                         int32_t *velocity_x_q16_16_per_s,
                         int32_t *velocity_y_q16_16_per_s);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_TOUCH_VELOCITY_Q_H */


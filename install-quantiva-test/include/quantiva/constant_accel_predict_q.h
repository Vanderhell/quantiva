#ifndef QUANTIVA_API_CONSTANT_ACCEL_PREDICT_Q_H
#define QUANTIVA_API_CONSTANT_ACCEL_PREDICT_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 position, velocity (units/s), acceleration (units/s^2). Predict
 * for dt_us <= 65535 using separately rounded nearest-even velocity and
 * half-acceleration displacement terms. False preserves output on invalid
 * pointer/duration or int32 result overflow. */
bool quantiva_constant_accel_predict_q(int32_t position_q16_16,
                                 int32_t velocity_q16_16_per_s,
                                 int32_t acceleration_q16_16_per_s2,
                                 uint32_t dt_us,
                                 int32_t *predicted_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CONSTANT_ACCEL_PREDICT_Q_H */


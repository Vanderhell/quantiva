#ifndef QUANTIVA_API_REQUIRED_VELOCITY_Q_H
#define QUANTIVA_API_REQUIRED_VELOCITY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return final speed magnitude sqrt(v0^2 + 2*a*dx) in Q16.16.
 * Inputs: signed Q16.16 velocity, acceleration, displacement. Nearest integer
 * raw result. Negative radicand, arithmetic range overflow, null output, or
 * result above INT32_MAX fails atomically. */
bool quantiva_required_velocity_q(int32_t initial_velocity_q16_16,
                            int32_t acceleration_q16_16_per_s2,
                            int32_t displacement_q16_16,
                            int32_t *speed_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_REQUIRED_VELOCITY_Q_H */


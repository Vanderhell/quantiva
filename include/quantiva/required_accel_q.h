#ifndef QUANTIVA_API_REQUIRED_ACCEL_Q_H
#define QUANTIVA_API_REQUIRED_ACCEL_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Solve vf^2 = vi^2 + 2*a*dx. Velocities and signed displacement are
 * Q16.16 (units/s and units); output is Q16.16 units/s^2. Round nearest-even.
 * Zero displacement or int32 result overflow fails atomically. */
bool quantiva_required_accel_q(int32_t initial_velocity_q16_16_per_s,
                         int32_t target_velocity_q16_16_per_s,
                         int32_t displacement_q16_16,
                         int32_t *acceleration_q16_16_per_s2);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_REQUIRED_ACCEL_Q_H */


#ifndef QUANTIVA_API_TRAJECTORY_TRAPEZOID_STEP_Q_H
#define QUANTIVA_API_TRAJECTORY_TRAPEZOID_STEP_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Integrate one Q16.16 position step from endpoint velocities (units/s).
 * dt is 0..65535 microseconds. Displacement rounds nearest-even. */
bool quantiva_trajectory_trapezoid_step_q(int32_t position_q16,
    int32_t velocity_start_q16_per_s, int32_t velocity_end_q16_per_s,
    uint32_t dt_us, int32_t *position_out_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_TRAJECTORY_TRAPEZOID_STEP_Q_H */


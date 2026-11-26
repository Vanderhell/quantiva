#ifndef QUANTIVA_API_TOUCH_CALIBRATE3_Q_H
#define QUANTIVA_API_TOUCH_CALIBRATE3_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



typedef struct {
    int16_t raw_x;
    int16_t raw_y;
    int16_t screen_x;
    int16_t screen_y;
} quantiva_touch_calibration_point_q;

/* Apply the exact 2D affine transform through three paired int16 points.
 * Returns screen coordinates as signed Q16.16, rounded nearest-even once.
 * Raw calibration points must be non-collinear. Outside-triangle queries
 * extrapolate. False for invalid pointers, aliasing outputs, singular raw
 * triangle, or Q16.16 overflow; failure preserves both outputs. */
bool quantiva_touch_calibrate3_q(const quantiva_touch_calibration_point_q calibration[3],
                           int16_t raw_x, int16_t raw_y,
                           int32_t *screen_x_q16_16,
                           int32_t *screen_y_q16_16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_TOUCH_CALIBRATE3_Q_H */


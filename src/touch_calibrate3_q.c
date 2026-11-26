#include "quantiva/touch_calibrate3_q.h"

#include <limits.h>
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + UINT64_C(1)
                     : (uint64_t)value;
}

static bool rational_q16_even(int64_t numerator, int64_t denominator,
                              int32_t *result)
{
    const bool negative = (numerator < 0) != (denominator < 0);
    const uint64_t mag = magnitude_i64(numerator);
    const uint64_t den = magnitude_i64(denominator);
    uint64_t whole, remainder, scaled_remainder, fraction, fraction_remainder;
    uint64_t magnitude_q16, limit;
    if (den == 0u) return false;
    whole = mag / den;
    remainder = mag % den;
    limit = negative ? (uint64_t)INT32_MAX + UINT64_C(1) : (uint64_t)INT32_MAX;
    if (whole > limit / UINT64_C(65536)) return false;
    if (whole == limit / UINT64_C(65536) && remainder != 0u &&
        limit % UINT64_C(65536) == 0u) return false;
    scaled_remainder = remainder * UINT64_C(65536);
    fraction = scaled_remainder / den;
    fraction_remainder = scaled_remainder % den;
    magnitude_q16 = whole * UINT64_C(65536) + fraction;
    if (fraction_remainder > den - fraction_remainder ||
        (fraction_remainder == den - fraction_remainder &&
         (magnitude_q16 & UINT64_C(1)) != 0u)) ++magnitude_q16;
    if (magnitude_q16 > limit) return false;
    if (negative) {
        if (magnitude_q16 == (uint64_t)INT32_MAX + UINT64_C(1)) {
            *result = INT32_MIN;
        } else {
            *result = -(int32_t)magnitude_q16;
        }
    } else {
        *result = (int32_t)magnitude_q16;
    }
    return true;
}

static int64_t delta_i16(int16_t a, int16_t b)
{
    return (int64_t)a - (int64_t)b;
}

static bool map_axis(int16_t screen0, int16_t screen1, int16_t screen2,
                     int64_t dx1, int64_t dy1, int64_t dx2, int64_t dy2,
                     int64_t qx, int64_t qy, int64_t determinant,
                     int32_t *result)
{
    const int64_t ds1 = delta_i16(screen1, screen0);
    const int64_t ds2 = delta_i16(screen2, screen0);
    const int64_t a_num = ds1 * dy2 - ds2 * dy1;
    const int64_t b_num = dx1 * ds2 - dx2 * ds1;
    const int64_t numerator = (int64_t)screen0 * determinant +
                              a_num * qx + b_num * qy;
    return rational_q16_even(numerator, determinant, result);
}

bool quantiva_touch_calibrate3_q(const quantiva_touch_calibration_point_q calibration[3],
                           int16_t raw_x, int16_t raw_y,
                           int32_t *screen_x_q16_16,
                           int32_t *screen_y_q16_16)
{
    int64_t dx1, dy1, dx2, dy2, determinant, qx, qy;
    int32_t out_x, out_y;
    if (calibration == NULL || screen_x_q16_16 == NULL || screen_y_q16_16 == NULL ||
        screen_x_q16_16 == screen_y_q16_16) return false;
    dx1 = delta_i16(calibration[1].raw_x, calibration[0].raw_x);
    dy1 = delta_i16(calibration[1].raw_y, calibration[0].raw_y);
    dx2 = delta_i16(calibration[2].raw_x, calibration[0].raw_x);
    dy2 = delta_i16(calibration[2].raw_y, calibration[0].raw_y);
    determinant = dx1 * dy2 - dx2 * dy1;
    if (determinant == 0) return false;
    qx = delta_i16(raw_x, calibration[0].raw_x);
    qy = delta_i16(raw_y, calibration[0].raw_y);
    if (!map_axis(calibration[0].screen_x, calibration[1].screen_x,
                  calibration[2].screen_x, dx1, dy1, dx2, dy2, qx, qy,
                  determinant, &out_x) ||
        !map_axis(calibration[0].screen_y, calibration[1].screen_y,
                  calibration[2].screen_y, dx1, dy1, dx2, dy2, qx, qy,
                  determinant, &out_y)) return false;
    *screen_x_q16_16 = out_x;
    *screen_y_q16_16 = out_y;
    return true;
}

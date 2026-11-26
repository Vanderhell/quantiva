#include "quantiva/touch_calibrate3_q.h"

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    const quantiva_touch_calibration_point_q p[3] = {
        {0, 0, 5, -2}, {10, 0, 25, -12}, {0, 10, 35, 38}
    };
    const quantiva_touch_calibration_point_q frac[3] = {
        {0, 0, 1, -1}, {4, 0, 3, -2}, {0, 4, 2, 1}
    };
    const quantiva_touch_calibration_point_q tie[3] = {
        {-32768, -32768, 0, 0}, {-32765, -32767, 0, 0},
        {-32767, 10923, -3, 0}
    };
    const quantiva_touch_calibration_point_q tie_half[3] = {
        {-32768, -32768, 0, 0}, {-32765, -32767, 0, 0},
        {-32767, 10923, -1, 0}
    };
    const quantiva_touch_calibration_point_q tie_negative[3] = {
        {-32768, -32768, 0, 0}, {-32765, -32767, 0, 0},
        {-32767, 10923, 3, 0}
    };
    const quantiva_touch_calibration_point_q singular[3] = {
        {0, 0, 1, 2}, {1, 1, 3, 4}, {2, 2, 5, 6}
    };
    int32_t x = 111, y = 222;
    unsigned i;

    assert(quantiva_touch_calibrate3_q(p, 3, 4, &x, &y));
    assert(x == 23 * 65536 && y == 11 * 65536);
    assert(quantiva_touch_calibrate3_q(&frac[0], 1, 1, &x, &y));
    assert(x == 114688 && y == -49152);
    assert(quantiva_touch_calibrate3_q(tie, -32767, -32768, &x, &y));
    assert(x == 2 && y == 0); /* +1.5 Q16 units ties to even. */
    assert(quantiva_touch_calibrate3_q(tie_half, -32767, -32768, &x, &y));
    assert(x == 0); /* +0.5 ties to even. */
    assert(quantiva_touch_calibrate3_q(tie_negative, -32767, -32768, &x, &y));
    assert(x == -2); /* -1.5 ties to even. */
    assert(!quantiva_touch_calibrate3_q(singular, 0, 0, &x, &y));
    assert(x == -2 && y == 0);
    assert(!quantiva_touch_calibrate3_q(NULL, 0, 0, &x, &y));
    assert(!quantiva_touch_calibrate3_q(p, 0, 0, NULL, &y));
    assert(!quantiva_touch_calibrate3_q(p, 0, 0, &x, &x));

    /* 100k deterministic comparisons against y=x and y=2*x-7. */
    {
        const quantiva_touch_calibration_point_q linear[3] = {
            {-32768, -32768, -32768, -32768},
            {32767, -32768, 32767, -32768},
            {-32768, 32767, -32768, 32767}
        };
        uint32_t state = UINT32_C(0xC0FFEE01);
        for (i = 0; i < 100000u; ++i) {
            int16_t qx, qy;
            int32_t expected_x, expected_y;
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            qx = (int16_t)(state >> 16);
            state = state * UINT32_C(1664525) + UINT32_C(1013904223);
            qy = (int16_t)(state >> 16);
            expected_x = (int32_t)qx * 65536;
            expected_y = (int32_t)qy * 65536;
            assert(quantiva_touch_calibrate3_q(linear, qx, qy, &x, &y));
            assert(x == expected_x && y == expected_y);
        }
    }
    /* A valid raw triangle can extrapolate beyond representable Q16.16. */
    {
        const quantiva_touch_calibration_point_q huge[3] = {
            {-32768, -32768, -32768, 0},
            {-32767, -32768, 32767, 0},
            {-32768, -32767, -32768, 1}
        };
        x = 7; y = 8;
        assert(!quantiva_touch_calibrate3_q(huge, 32767, 32767, &x, &y));
        assert(x == 7 && y == 8);
    }
    return 0;
}

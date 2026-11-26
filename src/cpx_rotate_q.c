#include "quantiva/cpx_rotate_q.h"
#include <limits.h>
#include <stddef.h>

#define Q30_K INT64_C(652032874)

static const int64_t atan_turns_q31[30] = {
    INT64_C(268435456), INT64_C(158466703), INT64_C(83729454), INT64_C(42502378),
    INT64_C(21333666), INT64_C(10677233), INT64_C(5339919), INT64_C(2670123),
    INT64_C(1335082), INT64_C(667543), INT64_C(333772), INT64_C(166886),
    INT64_C(83443), INT64_C(41722), INT64_C(20861), INT64_C(10430),
    INT64_C(5215), INT64_C(2608), INT64_C(1304), INT64_C(652), INT64_C(326),
    INT64_C(163), INT64_C(81), INT64_C(41), INT64_C(20), INT64_C(10),
    INT64_C(5), INT64_C(3), INT64_C(1), INT64_C(1)
};

static int64_t shift_zero(int64_t value, unsigned shift)
{
    uint64_t magnitude = value < 0 ? UINT64_C(0) - (uint64_t)value : (uint64_t)value;
    int64_t quotient = (int64_t)(magnitude >> shift);
    return value < 0 ? -quotient : quotient;
}

static int64_t round_q30_even(int64_t value)
{
    uint64_t magnitude = value < 0 ? UINT64_C(0) - (uint64_t)value : (uint64_t)value;
    uint64_t quotient = magnitude >> 30u;
    uint64_t remainder = magnitude & ((UINT64_C(1) << 30u) - 1u);
    if (remainder > (UINT64_C(1) << 29u) ||
        (remainder == (UINT64_C(1) << 29u) && (quotient & 1u) != 0u)) ++quotient;
    return value < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

bool quantiva_cpx_rotate_q(const quantiva_cpx_q *input, uint32_t angle_turns_q0_32,
                     quantiva_cpx_q *output)
{
    int32_t real, imag;
    int64_t x, y, z, result_real, result_imag;
    quantiva_cpx_q result;
    unsigned i;
    if (input == NULL || output == NULL) return false;
    real = input->real;
    imag = input->imag;
    x = (int64_t)real * Q30_K;
    y = (int64_t)imag * Q30_K;
    z = (int64_t)(angle_turns_q0_32 >> 1u);
    if ((angle_turns_q0_32 & UINT32_C(0x80000000)) != 0u) z -= INT64_C(2147483648);
    if (z > INT64_C(536870912)) { z -= INT64_C(1073741824); x = -x; y = -y; }
    else if (z < -INT64_C(536870912)) { z += INT64_C(1073741824); x = -x; y = -y; }
    for (i = 0u; i < 30u; ++i) {
        int64_t next_x, next_y;
        const int64_t sx = shift_zero(x, i), sy = shift_zero(y, i);
        if (z >= 0) { next_x = x - sy; next_y = y + sx; z -= atan_turns_q31[i]; }
        else { next_x = x + sy; next_y = y - sx; z += atan_turns_q31[i]; }
        x = next_x; y = next_y;
    }
    result_real = round_q30_even(x);
    result_imag = round_q30_even(y);
    if (result_real < INT32_MIN || result_real > INT32_MAX ||
        result_imag < INT32_MIN || result_imag > INT32_MAX) return false;
    result.real = (int32_t)result_real;
    result.imag = (int32_t)result_imag;
    *output = result;
    return true;
}

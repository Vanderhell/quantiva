#include "quantiva/cpx_symbol_slicer_q.h"

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t low;
    uint32_t high;
} square_sum_65;

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + UINT64_C(1)
                     : (uint64_t)value;
}

static square_sum_65 distance_squared(quantiva_cpx_q a, quantiva_cpx_q b)
{
    const int64_t dx = (int64_t)a.real - (int64_t)b.real;
    const int64_t dy = (int64_t)a.imag - (int64_t)b.imag;
    const uint64_t x = magnitude_i64(dx);
    const uint64_t y = magnitude_i64(dy);
    const uint64_t x2 = x * x;
    const uint64_t y2 = y * y;
    const uint64_t low = x2 + y2;
    const square_sum_65 result = {low, low < x2 ? 1u : 0u};
    return result;
}

static bool less_than(square_sum_65 a, square_sum_65 b)
{
    return a.high < b.high || (a.high == b.high && a.low < b.low);
}

bool quantiva_cpx_symbol_slicer_q(quantiva_cpx_q sample, const quantiva_cpx_q *constellation,
                            size_t count, size_t *selected_index)
{
    size_t best_index, i;
    square_sum_65 best;
    if (constellation == NULL || count == 0u || selected_index == NULL)
        return false;
    best_index = 0u;
    best = distance_squared(sample, constellation[0]);
    for (i = 1u; i < count; ++i) {
        const square_sum_65 candidate = distance_squared(sample, constellation[i]);
        if (less_than(candidate, best)) {
            best = candidate;
            best_index = i;
        }
    }
    *selected_index = best_index;
    return true;
}

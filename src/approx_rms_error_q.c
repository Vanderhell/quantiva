#include "quantiva/approx_rms_error_q.h"
#include <stddef.h>

static uint64_t isqrt_floor(uint64_t value)
{
    uint64_t low = 0u, high = UINT64_C(65536);
    while (low + 1u < high) {
        uint64_t middle = low + (high - low) / 2u;
        if (middle * middle <= value) low = middle;
        else high = middle;
    }
    return low;
}

bool quantiva_approx_rms_error_q(const int16_t *reference, const int16_t *approximation,
                           size_t count, uint32_t *rms_error)
{
    size_t i;
    uint64_t sum = 0u, mean_square, remainder, root, delta;
    if (reference == NULL || approximation == NULL || rms_error == NULL ||
        count == 0u || count > 65536u) return false;
    for (i = 0u; i < count; ++i) {
        int32_t difference = (int32_t)reference[i] - (int32_t)approximation[i];
        int64_t wide = difference;
        uint64_t magnitude = (uint64_t)(wide < 0 ? -wide : wide);
        sum += magnitude * magnitude;
    }
    mean_square = sum / (uint64_t)count;
    remainder = sum % (uint64_t)count;
    root = isqrt_floor(mean_square);
    delta = mean_square - root * root;
    if (delta > root ||
        (delta == root &&
         (remainder * UINT64_C(4) > (uint64_t)count ||
          (remainder * UINT64_C(4) == (uint64_t)count && (root & 1u) != 0u)))) ++root;
    *rms_error = (uint32_t)root;
    return true;
}

#include "quantiva/compress_savings_q.h"
#include <stddef.h>

bool quantiva_compress_savings_q(uint32_t original_bytes,
                           uint32_t compressed_bytes,
                           int32_t *savings_q16)
{
    int64_t delta;
    uint64_t magnitude, quotient, remainder;
    bool negative;

    if (savings_q16 == NULL || original_bytes == 0u) return false;
    delta = (int64_t)original_bytes - (int64_t)compressed_bytes;
    negative = delta < 0;
    magnitude = (uint64_t)(negative ? -delta : delta);
    magnitude <<= 16u;
    quotient = magnitude / original_bytes;
    remainder = magnitude % original_bytes;
    if (remainder > (uint64_t)original_bytes - remainder ||
        (remainder == (uint64_t)original_bytes - remainder &&
         (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    if (negative) {
        if (quotient > (uint64_t)INT32_MAX + UINT64_C(1)) return false;
        if (quotient == (uint64_t)INT32_MAX + UINT64_C(1)) {
            *savings_q16 = INT32_MIN;
        } else {
            *savings_q16 = -(int32_t)quotient;
        }
    } else {
        if (quotient > (uint64_t)INT32_MAX) return false;
        *savings_q16 = (int32_t)quotient;
    }
    return true;
}

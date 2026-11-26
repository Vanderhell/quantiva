#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/* Map touch delta to a clamped relative-contact score in Q16.16 [0,1].
 * detect_threshold must be less than full_contact_threshold. Values at/below
 * detect map to 0; values at/above full contact map to 65536. Interior values
 * use nearest-even linear interpolation. Invalid bounds/null output fail
 * without changing the output. */
bool quantiva_cap_proximity_score_q(int32_t touch_delta,
                              int32_t detect_threshold,
                              int32_t full_contact_threshold,
                              uint32_t *score_q16_16)
{
    int64_t span;
    int64_t offset;
    uint64_t numerator;
    uint64_t denominator;
    uint64_t quotient;
    uint64_t remainder;
    if (score_q16_16 == 0 || detect_threshold >= full_contact_threshold) {
        return false;
    }
    if (touch_delta <= detect_threshold) {
        *score_q16_16 = 0u;
        return true;
    }
    if (touch_delta >= full_contact_threshold) {
        *score_q16_16 = UINT32_C(65536);
        return true;
    }
    span = (int64_t)full_contact_threshold - (int64_t)detect_threshold;
    offset = (int64_t)touch_delta - (int64_t)detect_threshold;
    numerator = (uint64_t)offset * UINT64_C(65536);
    denominator = (uint64_t)span;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    *score_q16_16 = (uint32_t)quotient;
    return true;
}

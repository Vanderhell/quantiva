#include <stdbool.h>
#include <stdint.h>

bool quantiva_ring_epoch_expand_u32(uint64_t reference, uint32_t raw,
                              uint64_t *expanded)
{
    const uint32_t half = UINT32_C(0x80000000);
    uint32_t delta;
    uint64_t result;

    if (expanded == 0) {
        return false;
    }

    delta = raw - (uint32_t)reference;
    if (delta == half) {
        return false;
    }
    if (delta < half) {
        if (UINT64_MAX - reference < (uint64_t)delta) {
            return false;
        }
        result = reference + (uint64_t)delta;
    } else {
        uint32_t backward = 0u - delta;
        if (reference < (uint64_t)backward) {
            return false;
        }
        result = reference - (uint64_t)backward;
    }

    *expanded = result;
    return true;
}

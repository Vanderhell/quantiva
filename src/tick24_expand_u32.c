#include "quantiva/tick24_expand_u32.h"
#include <stddef.h>

#define QUANTIVA_TICK24_MASK UINT32_C(0x00ffffff)
#define QUANTIVA_TICK24_HALF UINT32_C(0x00800000)

bool quantiva_tick24_expand_u32(uint32_t reference, uint32_t raw24,
                          uint32_t *expanded)
{
    uint32_t forward;
    uint32_t result;
    if (expanded == NULL || raw24 > QUANTIVA_TICK24_MASK) return false;
    forward = (raw24 - (reference & QUANTIVA_TICK24_MASK)) & QUANTIVA_TICK24_MASK;
    if (forward == QUANTIVA_TICK24_HALF) return false;
    if (forward < QUANTIVA_TICK24_HALF) {
        if (UINT32_MAX - reference < forward) return false;
        result = reference + forward;
    } else {
        uint32_t backward = UINT32_C(0x01000000) - forward;
        if (reference < backward) return false;
        result = reference - backward;
    }
    *expanded = result;
    return true;
}

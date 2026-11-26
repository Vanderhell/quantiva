#include "quantiva/tick8_expand_u32.h"
#include <stddef.h>

bool quantiva_tick8_expand_u32(uint32_t reference, uint8_t raw,
                         uint32_t *expanded)
{
    uint8_t forward;
    uint32_t result;
    if (expanded == NULL) return false;
    forward = (uint8_t)(raw - (uint8_t)reference);
    if (forward == UINT8_C(0x80)) return false;
    if (forward < UINT8_C(0x80)) {
        if (UINT32_MAX - reference < (uint32_t)forward) return false;
        result = reference + (uint32_t)forward;
    } else {
        uint8_t backward = (uint8_t)(0u - (uint32_t)forward);
        if (reference < (uint32_t)backward) return false;
        result = reference - (uint32_t)backward;
    }
    *expanded = result;
    return true;
}

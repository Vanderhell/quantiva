#include "quantiva/decimal_prev_power10_u32.h"

bool quantiva_decimal_prev_power10_u32(uint32_t value, uint32_t *result)
{
    uint32_t power = 1u;
    if (result == 0 || value == 0u) return false;
    while (power <= value / 10u) {
        power *= 10u;
    }
    *result = power;
    return true;
}

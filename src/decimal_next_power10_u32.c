#include "quantiva/decimal_next_power10_u32.h"

bool quantiva_decimal_next_power10_u32(uint32_t value, uint32_t *result)
{
    uint32_t power = 1u;
    if (result == 0) return false;
    while (power < value) {
        if (power > UINT32_MAX / 10u) return false;
        power *= 10u;
    }
    *result = power;
    return true;
}

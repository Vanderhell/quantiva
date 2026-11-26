#include "quantiva/decimal_is_power10_u32.h"

bool quantiva_decimal_is_power10_u32(uint32_t value)
{
    while (value != 0u && value % 10u == 0u) {
        value /= 10u;
    }
    return value == 1u;
}

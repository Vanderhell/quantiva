#include "quantiva/ultimate_gain_q.h"

#include <stddef.h>

#define QUANTIVA_FOUR_OVER_PI_Q30 UINT32_C(1367130551)

bool quantiva_ultimate_gain_q(int32_t relay_amplitude_q16_16,
                        int32_t process_amplitude_q16_16,
                        int32_t *gain_q16_16)
{
    uint64_t numerator;
    uint64_t denominator;
    uint64_t quotient;
    uint64_t remainder;

    if (gain_q16_16 == NULL || relay_amplitude_q16_16 <= 0 ||
        process_amplitude_q16_16 <= 0) {
        return false;
    }

    numerator = (uint64_t)(uint32_t)relay_amplitude_q16_16 *
                (uint64_t)QUANTIVA_FOUR_OVER_PI_Q30;
    denominator = (uint64_t)(uint32_t)process_amplitude_q16_16 << 14;
    quotient = numerator / denominator;
    remainder = numerator % denominator;

    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (quotient > (uint64_t)INT32_MAX) {
        return false;
    }

    *gain_q16_16 = (int32_t)quotient;
    return true;
}

#include "quantiva/cpx_peak_power_q.h"

#include <stddef.h>

bool quantiva_cpx_peak_power_q(const quantiva_cpx_q *samples, size_t count,
                         uint64_t *peak_power)
{
    uint64_t maximum = 0u;
    size_t i;
    if (samples == NULL || count == 0u || peak_power == NULL) return false;
    for (i = 0u; i < count; ++i) {
        const int64_t real = samples[i].real;
        const int64_t imag = samples[i].imag;
        const uint64_t power = (uint64_t)(real * real) +
                               (uint64_t)(imag * imag);
        if (power > maximum) maximum = power;
    }
    *peak_power = maximum;
    return true;
}

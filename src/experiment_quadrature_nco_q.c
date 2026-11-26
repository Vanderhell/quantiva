#include "quantiva/quadrature_nco_q.h"
#include "quantiva/sine_lut_interp_q.h"
#include <stddef.h>

bool quantiva_experiment_quadrature_nco_q(const int32_t *sine_table, uint32_t count,
                                    uint32_t *phase, uint32_t increment,
                                    int32_t *i_sample, int32_t *q_sample)
{
    int32_t i_value, q_value;
    uint32_t current;
    if (sine_table == NULL || count == 0u || phase == NULL ||
        i_sample == NULL || q_sample == NULL || i_sample == q_sample) return false;
    current = *phase;
    if (!quantiva_sine_lut_interp_q(sine_table, count, current, &i_value) ||
        !quantiva_sine_lut_interp_q(sine_table, count,
                              current + UINT32_C(0x40000000), &q_value)) return false;
    *i_sample = i_value;
    *q_sample = q_value;
    *phase = current + increment;
    return true;
}

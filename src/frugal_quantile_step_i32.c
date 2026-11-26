#include "quantiva/frugal.h"
#include <stddef.h>

bool quantiva_frugal_quantile_i32_experiment_init(quantiva_frugal_quantile_i32_experiment_state *state,
                                            uint16_t p_q16)
{
    if ((state == NULL) || (p_q16 == 0u)) return false;
    state->estimate = 0;
    state->p_q16 = p_q16;
    state->initialized = false;
    return true;
}

bool quantiva_frugal_quantile_i32_experiment_step(quantiva_frugal_quantile_i32_experiment_state *state,
                                            int32_t sample, uint16_t random_q16)
{
    uint32_t p;
    if ((state == NULL) || (state->p_q16 == 0u)) return false;
    if (!state->initialized) {
        state->estimate = sample;
        state->initialized = true;
        return true;
    }
    p = state->p_q16;
    if ((sample > state->estimate) && ((uint32_t)random_q16 >= 65536u - p)) {
        ++state->estimate;
    } else if ((sample < state->estimate) && ((uint32_t)random_q16 >= p)) {
        --state->estimate;
    }
    return true;
}

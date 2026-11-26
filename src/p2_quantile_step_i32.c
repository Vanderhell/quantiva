#include "quantiva/p2.h"
#include <float.h>
#include <stddef.h>

bool quantiva_p2_quantile_i32_experiment_init(quantiva_p2_quantile_i32_experiment_state *state,
                                        uint32_t p_q16)
{
    quantiva_p2_quantile_i32_experiment_state initial = {0};
#if (FLT_RADIX != 2) || (DBL_MANT_DIG < 53)
    (void)initial;
    (void)p_q16;
    return false;
#endif
    if ((state == NULL) || (p_q16 == 0u) || (p_q16 >= 65536u)) return false;
    initial.p_q16 = p_q16;
    *state = initial;
    return true;
}

bool quantiva_p2_quantile_i32_experiment_step(quantiva_p2_quantile_i32_experiment_state *state,
                                        int32_t sample)
{
    uint8_t i, j, k;
    double p;
    if ((state == NULL) || (state->p_q16 == 0u) || (state->p_q16 >= 65536u) ||
        (state->init_count > 5u) || (state->count >= UINT64_C(9007199254740991))) {
        return false;
    }
    if (state->init_count < 5u) {
        i = state->init_count;
        while ((i > 0u) && (state->initial[i - 1u] > sample)) {
            state->initial[i] = state->initial[i - 1u];
            --i;
        }
        state->initial[i] = sample;
        ++state->init_count;
        ++state->count;
        if (state->init_count == 5u) {
            p = (double)state->p_q16 / 65536.0;
            for (i = 0u; i < 5u; ++i) {
                state->q[i] = (double)state->initial[i];
                state->n[i] = (double)(i + 1u);
            }
            state->desired_n[0] = 1.0;
            state->desired_n[1] = 1.0 + 2.0 * p;
            state->desired_n[2] = 1.0 + 4.0 * p;
            state->desired_n[3] = 3.0 + 2.0 * p;
            state->desired_n[4] = 5.0;
        }
        return true;
    }
    p = (double)state->p_q16 / 65536.0;
    if ((double)sample < state->q[0]) {
        state->q[0] = (double)sample;
        k = 0u;
    } else if ((double)sample >= state->q[4]) {
        state->q[4] = (double)sample;
        k = 3u;
    } else {
        for (k = 0u; k < 4u; ++k) {
            if (((double)sample >= state->q[k]) && ((double)sample < state->q[k + 1u])) break;
        }
    }
    for (j = (uint8_t)(k + 1u); j < 5u; ++j) state->n[j] += 1.0;
    state->desired_n[1] += p / 2.0;
    state->desired_n[2] += p;
    state->desired_n[3] += (1.0 + p) / 2.0;
    state->desired_n[4] += 1.0;
    for (i = 1u; i <= 3u; ++i) {
        double delta = state->desired_n[i] - state->n[i];
        int step = (delta >= 1.0) ? 1 : ((delta <= -1.0) ? -1 : 0);
        double parabolic;
        if ((step == 0) || ((step > 0) && (state->n[i + 1u] - state->n[i] <= 1.0)) ||
            ((step < 0) && (state->n[i - 1u] - state->n[i] >= -1.0))) continue;
        parabolic = state->q[i] + ((double)step / (state->n[i + 1u] - state->n[i - 1u])) *
            ((state->n[i] - state->n[i - 1u] + (double)step) *
             (state->q[i + 1u] - state->q[i]) / (state->n[i + 1u] - state->n[i]) +
             (state->n[i + 1u] - state->n[i] - (double)step) *
             (state->q[i] - state->q[i - 1u]) / (state->n[i] - state->n[i - 1u]));
        if ((state->q[i - 1u] < parabolic) && (parabolic < state->q[i + 1u])) {
            state->q[i] = parabolic;
        } else {
            uint8_t neighbor = (uint8_t)((int)i + step);
            state->q[i] += (double)step * (state->q[neighbor] - state->q[i]) /
                (state->n[neighbor] - state->n[i]);
        }
        state->n[i] += (double)step;
    }
    ++state->count;
    return true;
}

bool quantiva_p2_quantile_i32_experiment_estimate(
    const quantiva_p2_quantile_i32_experiment_state *state, double *estimate_out)
{
    if ((state == NULL) || (estimate_out == NULL) || (state->init_count != 5u) ||
        (state->count < 5u)) return false;
    *estimate_out = state->q[2];
    return true;
}

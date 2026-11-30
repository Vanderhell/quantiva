#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include "pc_p2.h"

int main(void)
{
    pc_p2_quantile_i32_experiment_state state;
    double out = 123.0;
    int32_t samples[] = {4, 1, 3, 2, 5, 6};
    unsigned i;
    assert(!pc_p2_quantile_i32_experiment_init(&state, 0u));
    assert(!pc_p2_quantile_i32_experiment_init(&state, 65536u));
    assert(pc_p2_quantile_i32_experiment_init(&state, 32768u));
    assert(!pc_p2_quantile_i32_experiment_estimate(&state, &out) && out == 123.0);
    for (i = 0u; i < 5u; ++i) assert(pc_p2_quantile_i32_experiment_step(&state, samples[i]));
    assert(pc_p2_quantile_i32_experiment_estimate(&state, &out) && out == 3.0);
    assert(pc_p2_quantile_i32_experiment_step(&state, samples[5]));
    assert(pc_p2_quantile_i32_experiment_estimate(&state, NULL) == false);
    assert(!pc_p2_quantile_i32_experiment_step(NULL, 1));
    return 0;
}

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include "pc_frugal.h"

int main(void)
{
    pc_frugal_quantile_i32_experiment_state s;
    assert(!pc_frugal_quantile_i32_experiment_init(&s, 0u));
    assert(pc_frugal_quantile_i32_experiment_init(&s, 32768u));
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MIN, 0u));
    assert(s.estimate == INT32_MIN);
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MAX, 32768u));
    assert(s.estimate == INT32_MIN + 1);
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MIN, 32768u));
    assert(s.estimate == INT32_MIN);
    assert(pc_frugal_quantile_i32_experiment_init(&s, 1u));
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MIN, 0u));
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MAX, UINT16_MAX));
    assert(s.estimate == INT32_MIN + 1);
    assert(pc_frugal_quantile_i32_experiment_init(&s, UINT16_MAX));
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MAX, 0u));
    assert(pc_frugal_quantile_i32_experiment_step(&s, INT32_MIN, UINT16_MAX));
    assert(s.estimate == INT32_MAX - 1);
    assert(!pc_frugal_quantile_i32_experiment_step(NULL, 0, 0u));
    return 0;
}

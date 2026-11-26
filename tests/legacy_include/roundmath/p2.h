#ifndef RM_P2_QUANTILE_STEP_I32_EXPERIMENT_H
#define RM_P2_QUANTILE_STEP_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t p_q16;
    uint8_t init_count;
    uint64_t count;
    int32_t initial[5];
    double q[5];
    double n[5];
    double desired_n[5];
} pc_p2_quantile_i32_experiment_state;

bool pc_p2_quantile_i32_experiment_init(pc_p2_quantile_i32_experiment_state *state,
                                        uint32_t p_q16);
bool pc_p2_quantile_i32_experiment_step(pc_p2_quantile_i32_experiment_state *state,
                                        int32_t sample);
bool pc_p2_quantile_i32_experiment_estimate(
    const pc_p2_quantile_i32_experiment_state *state, double *estimate_out);
#endif

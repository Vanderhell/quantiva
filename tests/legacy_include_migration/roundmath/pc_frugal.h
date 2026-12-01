#ifndef RM_FRUGAL_QUANTILE_STEP_I32_EXPERIMENT_H
#define RM_FRUGAL_QUANTILE_STEP_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t estimate;
    uint16_t p_q16;
    bool initialized;
} pc_frugal_quantile_i32_state;

bool pc_frugal_quantile_i32_init(pc_frugal_quantile_i32_state *state,
                                            uint16_t p_q16);
bool pc_frugal_quantile_i32_step(pc_frugal_quantile_i32_state *state,
                                            int32_t sample, uint16_t random_q16);
#endif

#ifndef QUANTIVA_API_P2_H
#define QUANTIVA_API_P2_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
    uint32_t p_q16;
    uint8_t init_count;
    uint64_t count;
    int32_t initial[5];
    double q[5];
    double n[5];
    double desired_n[5];
} quantiva_p2_quantile_i32_experiment_state;

bool quantiva_p2_quantile_i32_experiment_init(quantiva_p2_quantile_i32_experiment_state *state,
                                        uint32_t p_q16);
bool quantiva_p2_quantile_i32_experiment_step(quantiva_p2_quantile_i32_experiment_state *state,
                                        int32_t sample);
bool quantiva_p2_quantile_i32_experiment_estimate(
    const quantiva_p2_quantile_i32_experiment_state *state, double *estimate_out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_P2_H */


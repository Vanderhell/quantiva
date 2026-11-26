#ifndef QUANTIVA_API_FRUGAL_H
#define QUANTIVA_API_FRUGAL_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct {
    int32_t estimate;
    uint16_t p_q16;
    bool initialized;
} quantiva_frugal_quantile_i32_experiment_state;

bool quantiva_frugal_quantile_i32_experiment_init(quantiva_frugal_quantile_i32_experiment_state *state,
                                            uint16_t p_q16);
bool quantiva_frugal_quantile_i32_experiment_step(quantiva_frugal_quantile_i32_experiment_state *state,
                                            int32_t sample, uint16_t random_q16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_FRUGAL_H */


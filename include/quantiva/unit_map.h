#ifndef QUANTIVA_API_UNIT_MAP_H
#define QUANTIVA_API_UNIT_MAP_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_q_unit_interval_map_experiment(int32_t value,int32_t input_min,int32_t input_max,uint32_t *q0_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_UNIT_MAP_H */


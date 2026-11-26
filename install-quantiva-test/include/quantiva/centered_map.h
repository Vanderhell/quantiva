#ifndef QUANTIVA_API_CENTERED_MAP_H
#define QUANTIVA_API_CENTERED_MAP_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_q_centered_map_experiment(int32_t value,int32_t center,uint32_t radius,int32_t *q1_15);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CENTERED_MAP_H */


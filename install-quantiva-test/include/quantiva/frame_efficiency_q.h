#ifndef QUANTIVA_API_FRAME_EFFICIENCY_Q_H
#define QUANTIVA_API_FRAME_EFFICIENCY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_frame_efficiency_q_experiment(uint32_t payload_bytes, uint32_t total_bytes, unsigned fractional_bits, uint32_t *efficiency);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_FRAME_EFFICIENCY_Q_H */


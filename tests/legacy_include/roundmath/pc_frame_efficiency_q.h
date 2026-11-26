#ifndef RM_FRAME_EFFICIENCY_Q_EXPERIMENT_H
#define RM_FRAME_EFFICIENCY_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_frame_efficiency_q_experiment(uint32_t payload_bytes, uint32_t total_bytes, unsigned fractional_bits, uint32_t *efficiency);
#endif

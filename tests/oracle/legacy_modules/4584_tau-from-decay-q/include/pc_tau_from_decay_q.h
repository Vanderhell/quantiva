#ifndef RM_TAU_FROM_DECAY_Q_H
#define RM_TAU_FROM_DECAY_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Invert Q0.16 retention in [24109,65536) to nearest-even integer tau steps,
 * where retention = exp(-1/tau). */
bool pc_tau_from_decay_q(uint32_t retention_q16, uint32_t *tau_steps);

#endif

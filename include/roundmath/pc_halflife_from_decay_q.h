#ifndef RM_HALFLIFE_FROM_DECAY_Q_H
#define RM_HALFLIFE_FROM_DECAY_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Invert a Q0.16 retention in [0.5, 1) to its nearest-even integer
 * half-life in update steps. Unity and values outside that domain fail. */
bool pc_halflife_from_decay_q(uint32_t retention_q16,
                              uint32_t *half_life_steps);

#endif

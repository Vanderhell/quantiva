#ifndef QUANTIVA_API_HALFLIFE_FROM_DECAY_Q_H
#define QUANTIVA_API_HALFLIFE_FROM_DECAY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Invert a Q0.16 retention in [0.5, 1) to its nearest-even integer
 * half-life in update steps. Unity and values outside that domain fail. */
bool quantiva_halflife_from_decay_q(uint32_t retention_q16,
                              uint32_t *half_life_steps);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_HALFLIFE_FROM_DECAY_Q_H */


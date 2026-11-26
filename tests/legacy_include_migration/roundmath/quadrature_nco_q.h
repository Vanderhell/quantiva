#ifndef RM_EXPERIMENT_QUADRATURE_NCO_Q_H
#define RM_EXPERIMENT_QUADRATURE_NCO_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Outputs sine at the current phase to i_sample and cosine to q_sample,
 * then advances caller-owned phase by increment modulo 2^32.
 * Writable objects must not overlap. */
bool pc_experiment_quadrature_nco_q(const int32_t *sine_table, uint32_t count,
                                    uint32_t *phase, uint32_t increment,
                                    int32_t *i_sample, int32_t *q_sample);
#endif

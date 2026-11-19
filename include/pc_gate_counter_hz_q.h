#ifndef PRIMITIVECORE_RM_GATE_COUNTER_HZ_Q_H
#define PRIMITIVECORE_RM_GATE_COUNTER_HZ_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Measure cycles counted during gate_ticks ticks of timer_hz reference.
 * Return cycles*timer_hz/gate_ticks as unsigned Q16.16 Hz, nearest ties
 * to even. Zero gate or null output fails. Unrepresentable results fail.
 * All failures leave *frequency_q16 unchanged.
 */
bool pc_gate_counter_hz_q(uint32_t cycles, uint32_t timer_hz,
                          uint32_t gate_ticks, uint32_t *frequency_q16);

#endif

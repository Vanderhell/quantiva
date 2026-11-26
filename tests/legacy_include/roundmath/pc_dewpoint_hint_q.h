#ifndef RM_DEWPOINT_HINT_Q_H
#define RM_DEWPOINT_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Buck water-model dew point from RH basis points and air centi-Celsius.
 * Supports air 0..50 C and results >= -20 C. Failure preserves output. */
bool pc_dewpoint_hint_q(uint16_t relative_humidity_bp,
                        int16_t air_temperature_centi_c,
                        int16_t *dewpoint_centi_c);
#endif

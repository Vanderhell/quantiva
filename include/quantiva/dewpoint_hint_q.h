#ifndef QUANTIVA_API_DEWPOINT_HINT_Q_H
#define QUANTIVA_API_DEWPOINT_HINT_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Buck water-model dew point from RH basis points and air centi-Celsius.
 * Supports air 0..50 C and results >= -20 C. Failure preserves output. */
bool quantiva_dewpoint_hint_q(uint16_t relative_humidity_bp,
                        int16_t air_temperature_centi_c,
                        int16_t *dewpoint_centi_c);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_DEWPOINT_HINT_Q_H */


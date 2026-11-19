#ifndef RM_HEAT_INDEX_HINT_Q_H
#define RM_HEAT_INDEX_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>
/* NWS heat-index estimate. Temperature and output are centi-degrees F;
 * humidity is basis points. Supports 40..112 F and 0..10000 bp. */
bool pc_heat_index_hint_q(int16_t air_temperature_centi_f,
                          uint16_t relative_humidity_bp,
                          int16_t *heat_index_centi_f);
#endif

#ifndef RM_Q_DECIMAL_PLACES_H
#define RM_Q_DECIMAL_PLACES_H
#include <stdbool.h>
#include <stdint.h>
/* Return the minimum decimal fractional digits needed to represent
 * raw / 2^fractional_bits exactly. fractional_bits must be 0..63.
 * False on invalid count or null output; failure preserves *places. */
bool pc_q_decimal_places(int64_t raw, unsigned fractional_bits,
                         unsigned *places);
#endif

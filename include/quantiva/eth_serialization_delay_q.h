#ifndef QUANTIVA_API_ETH_SERIALIZATION_DELAY_Q_H
#define QUANTIVA_API_ETH_SERIALIZATION_DELAY_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Convert an already selected serialized bit count to nanoseconds using
 * nearest/ties-to-even rounding. Zero bitrate or null output fails atomically.
 * Queue, propagation, and inter-frame idle time are not included. */
bool quantiva_eth_serialization_delay_q(uint32_t serialized_bits,
                                  uint32_t link_rate_bps,
                                  uint64_t *delay_ns);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_ETH_SERIALIZATION_DELAY_Q_H */


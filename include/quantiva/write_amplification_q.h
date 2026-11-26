#ifndef QUANTIVA_API_WRITE_AMPLIFICATION_Q_H
#define QUANTIVA_API_WRITE_AMPLIFICATION_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/*
 * Encode physical_bytes / host_bytes as unsigned Q16.16, nearest-even.
 * Zero host_bytes or an unrepresentable result fails without changing *waf_q16.
 */
bool quantiva_write_amplification_q(uint32_t physical_bytes,
                              uint32_t host_bytes,
                              uint32_t *waf_q16);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_WRITE_AMPLIFICATION_Q_H */


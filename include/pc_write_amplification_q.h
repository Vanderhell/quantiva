#ifndef RM_WRITE_AMPLIFICATION_Q_H
#define RM_WRITE_AMPLIFICATION_Q_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Encode physical_bytes / host_bytes as unsigned Q16.16, nearest-even.
 * Zero host_bytes or an unrepresentable result fails without changing *waf_q16.
 */
bool pc_write_amplification_q(uint32_t physical_bytes,
                              uint32_t host_bytes,
                              uint32_t *waf_q16);

#endif

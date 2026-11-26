#ifndef RM_COMPRESS_SAVINGS_Q_H
#define RM_COMPRESS_SAVINGS_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Signed Q16.16 savings = (original_bytes-compressed_bytes)/original_bytes.
 * Positive means compression; negative means expansion. original_bytes must
 * be nonzero. Nearest-even rounding; false on null output or int32 overflow,
 * preserving *savings_q16 on failure. */
bool pc_compress_savings_q(uint32_t original_bytes,
                           uint32_t compressed_bytes,
                           int32_t *savings_q16);
#endif

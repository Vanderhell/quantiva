#ifndef RM_LUT_COMPRESSION_RATIO_Q_H
#define RM_LUT_COMPRESSION_RATIO_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Return original_bytes/compressed_bytes in unsigned Q(fractional_bits), nearest-even.
 * compressed_bytes must be nonzero; fractional_bits is 0..31. Failure preserves output. */
bool pc_lut_compression_ratio_q(uint32_t original_bytes, uint32_t compressed_bytes,
                                unsigned fractional_bits, uint32_t *ratio_q);
#endif

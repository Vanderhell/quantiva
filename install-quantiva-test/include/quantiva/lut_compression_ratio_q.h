#ifndef QUANTIVA_API_LUT_COMPRESSION_RATIO_Q_H
#define QUANTIVA_API_LUT_COMPRESSION_RATIO_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return original_bytes/compressed_bytes in unsigned Q(fractional_bits), nearest-even.
 * compressed_bytes must be nonzero; fractional_bits is 0..31. Failure preserves output. */
bool quantiva_lut_compression_ratio_q(uint32_t original_bytes, uint32_t compressed_bytes,
                                unsigned fractional_bits, uint32_t *ratio_q);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_LUT_COMPRESSION_RATIO_Q_H */


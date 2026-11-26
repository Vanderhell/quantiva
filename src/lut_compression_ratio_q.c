#include "quantiva/lut_compression_ratio_q.h"
#include <stddef.h>

bool quantiva_lut_compression_ratio_q(uint32_t original_bytes, uint32_t compressed_bytes,
                                unsigned fractional_bits, uint32_t *ratio_q)
{
    uint64_t scaled, quotient, remainder;
    if (ratio_q == NULL || compressed_bytes == 0u || fractional_bits > 31u) return false;
    scaled = (uint64_t)original_bytes << fractional_bits;
    quotient = scaled / compressed_bytes;
    remainder = scaled % compressed_bytes;
    if (remainder > (uint64_t)compressed_bytes - remainder ||
        (remainder == (uint64_t)compressed_bytes - remainder && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *ratio_q = (uint32_t)quotient;
    return true;
}

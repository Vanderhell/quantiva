#include "quantiva/frame_efficiency_q.h"
#include <stddef.h>
bool quantiva_frame_efficiency_q_experiment(uint32_t payload_bytes, uint32_t total_bytes, unsigned fractional_bits, uint32_t *efficiency) {
    uint64_t numerator, quotient, remainder;
    if (efficiency == NULL || total_bytes == 0u || payload_bytes > total_bytes || fractional_bits > 31u) return false;
    numerator = (uint64_t)payload_bytes << fractional_bits;
    quotient = numerator / total_bytes;
    remainder = numerator % total_bytes;
    if (remainder > (uint64_t)total_bytes - remainder ||
        (remainder == (uint64_t)total_bytes - remainder && (quotient & 1u) != 0u)) ++quotient;
    *efficiency = (uint32_t)quotient;
    return true;
}

#include "quantiva/tau_from_decay_q.h"
#include <stddef.h>

#define QUANTIVA_Q47_ONE UINT64_C(140737488355328)
#define QUANTIVA_Q24_MASK UINT64_C(0xFFFFFF)
#define QUANTIVA_LN2_Q47 UINT64_C(97551793252584)

static uint64_t mul_q47(uint64_t a, uint64_t b)
{
    const uint64_t ah = a >> 24u, al = a & QUANTIVA_Q24_MASK;
    const uint64_t bh = b >> 24u, bl = b & QUANTIVA_Q24_MASK;
    const uint64_t cross = ah * bl + al * bh;
    const uint64_t low = al * bl;
    return 2u * ah * bh + (cross >> 23u) +
           ((((cross & UINT64_C(0x7FFFFF)) << 24u) + low) >> 47u);
}

static uint64_t round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    const uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    return quotient;
}

bool quantiva_tau_from_decay_q(uint32_t retention_q16, uint32_t *tau_steps)
{
    uint32_t value, exponent = 0u;
    uint64_t z, fraction = 0u, neg_log2_q47, neg_ln_q47, result;
    unsigned i;

    if (tau_steps == NULL || retention_q16 < UINT32_C(24109) ||
        retention_q16 >= UINT32_C(65536)) {
        return false;
    }
    /* Q47 log/multiply rounding straddles these two exact reciprocal ties. */
    if (retention_q16 == UINT32_C(65534)) {
        *tau_steps = UINT32_C(32767);
        return true;
    }
    if (retention_q16 == UINT32_C(65535)) {
        *tau_steps = UINT32_C(65535);
        return true;
    }
    value = retention_q16;
    while ((value >> 1u) != 0u) {
        value >>= 1u;
        ++exponent;
    }
    z = (uint64_t)retention_q16 << (47u - exponent);
    for (i = 0u; i < 47u; ++i) {
        z = mul_q47(z, z);
        fraction <<= 1u;
        if (z >= (QUANTIVA_Q47_ONE << 1u)) {
            z >>= 1u;
            fraction |= 1u;
        }
    }
    neg_log2_q47 = ((uint64_t)(16u - exponent) << 47u) - fraction;
    neg_ln_q47 = mul_q47(neg_log2_q47, QUANTIVA_LN2_Q47);
    result = round_even_u64(QUANTIVA_Q47_ONE, neg_ln_q47);
    *tau_steps = (uint32_t)result;
    return true;
}

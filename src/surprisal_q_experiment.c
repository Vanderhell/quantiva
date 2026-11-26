#include <stdbool.h>
#include <stdint.h>

#define ONE UINT32_C(65536)
#define Q32_ONE UINT64_C(4294967296)

static uint64_t neg_log2_probability_q32(uint32_t raw)
{
    uint32_t v=raw, exponent=0u, fraction=0u;
    uint64_t z;
    unsigned i;
    while ((v>>1u)!=0u) { v>>=1u; ++exponent; }
    z=(uint64_t)raw << (31u-exponent);
    for (i=0u;i<32u;++i) {
        z=(z*z)>>31u;
        fraction<<=1u;
        if (z>=Q32_ONE) { z>>=1u; fraction|=1u; }
    }
    return ((uint64_t)(16u-exponent)<<32u)-fraction;
}

bool quantiva_surprisal_q_experiment(uint32_t probability_q16,uint32_t *surprisal_q16)
{
    uint64_t raw, quotient, remainder;
    if ((surprisal_q16==0)||(probability_q16==0u)||(probability_q16>ONE)) return false;
    raw=neg_log2_probability_q32(probability_q16);
    quotient=raw>>16u;
    remainder=raw&UINT64_C(0xffff);
    if ((remainder>UINT64_C(0x8000))||
        ((remainder==UINT64_C(0x8000))&&((quotient&1u)!=0u))) ++quotient;
    *surprisal_q16=(uint32_t)quotient;
    return true;
}

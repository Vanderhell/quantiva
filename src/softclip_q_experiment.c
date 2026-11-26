#include "quantiva/softclip_q.h"
#include <stddef.h>
#include <stdint.h>

bool quantiva_softclip_q_experiment(int32_t raw,unsigned frac_bits,int32_t *out)
{
    uint64_t scale,mag,num,den,q,r;
    int64_t signed_q;
    if(out==NULL||frac_bits==0u||frac_bits>30u)return false;
    scale=UINT64_C(1)<<frac_bits;
    mag=raw<0?(uint64_t)(-(int64_t)raw):(uint64_t)raw;
    num=mag*scale;
    den=scale+mag;
    q=num/den;
    r=num%den;
    if(r>den-r||(r==den-r&&(q&1u)!=0u))++q;
    signed_q=raw<0?-(int64_t)q:(int64_t)q;
    *out=(int32_t)signed_q;
    return true;
}

#include "quantiva/dice_bits.h"
static unsigned popcount32(uint32_t x)
{
    x-=(x>>1u)&UINT32_C(0x55555555);
    x=(x&UINT32_C(0x33333333))+((x>>2u)&UINT32_C(0x33333333));
    x=(x+(x>>4u))&UINT32_C(0x0F0F0F0F);x+=x>>8u;x+=x>>16u;
    return (unsigned)(x&UINT32_C(0x3F));
}
bool quantiva_dice_bits_q_experiment(uint32_t a,uint32_t b,unsigned bit_count,uint32_t *score_q16)
{
    uint32_t mask,inter,denom,num,q,r;
    if(score_q16==0||bit_count==0u||bit_count>32u)return false;
    mask=bit_count==32u?UINT32_MAX:((UINT32_C(1)<<bit_count)-1u);a&=mask;b&=mask;
    inter=popcount32(a&b);denom=popcount32(a)+popcount32(b);
    if(denom==0u){*score_q16=UINT32_C(65536);return true;}
    num=inter*UINT32_C(131072);q=num/denom;r=num%denom;
    if(r>denom-r||(r==denom-r&&(q&1u)))++q;
    *score_q16=q;return true;
}

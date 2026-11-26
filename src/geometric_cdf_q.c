#include "quantiva/geometric_cdf_q.h"
static uint64_t mul_q32(uint64_t a,uint64_t b){if(a==(UINT64_C(1)<<32u)&&b==(UINT64_C(1)<<32u))return UINT64_C(1)<<32u;uint64_t n=a*b,q=n>>32u,r=(uint32_t)n;if(r>UINT32_C(0x80000000)||(r==UINT32_C(0x80000000)&&(q&1u)))q++;return q;}
static uint32_t q32_to_q16(uint64_t x){uint64_t q=x>>16u,r=x&UINT64_C(0xFFFF);if(r>UINT64_C(0x8000)||(r==UINT64_C(0x8000)&&(q&1u)))q++;return(uint32_t)q;}
bool quantiva_geometric_cdf_q(uint32_t p,uint32_t k,uint32_t*out){if(!out||p>65536u)return false;uint64_t base=(uint64_t)(65536u-p)<<16u,power=UINT64_C(1)<<32u,exponent=(uint64_t)k+1u;while(exponent){if(exponent&1u)power=mul_q32(power,base);exponent>>=1u;if(exponent)base=mul_q32(base,base);}*out=q32_to_q16((UINT64_C(1)<<32u)-power);return true;}

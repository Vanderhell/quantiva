#include "quantiva/poisson_pmf_small_q.h"
static uint64_t div_even(uint64_t n,uint32_t d){uint64_t q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return q;}
static uint64_t mul_q32(uint64_t a,uint64_t b){if(a==(UINT64_C(1)<<32u)&&b==(UINT64_C(1)<<32u))return UINT64_C(1)<<32u;uint64_t n=a*b,q=n>>32u,r=(uint32_t)n;if(r>UINT32_C(0x80000000)||(r==UINT32_C(0x80000000)&&(q&1u)))q++;return q;}
static uint32_t q32_to_q16(uint64_t x){uint64_t q=x>>16u,r=x&UINT64_C(0xffff);if(r>UINT64_C(0x8000)||(r==UINT64_C(0x8000)&&(q&1u)))q++;return(uint32_t)q;}
static uint64_t exp_neg_q32(uint64_t x){uint64_t term=UINT64_C(1)<<32u;int64_t sum=(int64_t)term;for(uint32_t i=1;i<=24u;i++){term=div_even(mul_q32(term,x),i);sum+=(i&1u)?-(int64_t)term:(int64_t)term;}return(uint64_t)sum;}
bool quantiva_poisson_pmf_small_q(uint32_t lambda,uint32_t k,uint32_t*out){if(!out||lambda>65536u||k>16u)return false;uint64_t x=(uint64_t)lambda<<16u,mass=exp_neg_q32(x);for(uint32_t i=1;i<=k;i++){mass=div_even(mul_q32(mass,x),i);}*out=q32_to_q16(mass);return true;}

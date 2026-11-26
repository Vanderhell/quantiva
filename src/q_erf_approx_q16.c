#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_erf_approx_q16.h"
#define ERF_SCALE (UINT64_C(1) << 30)
#define ERF_TWO_OVER_SQRT_PI_Q30 UINT64_C(1211587905)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_erf_approx_q16(int32_t x,int32_t*out){uint64_t a,xq,x2,term;int64_t sum,v;unsigned n;if(!out||x < -65536||x>65536)return false;a=x<0?(uint64_t)(-(int64_t)x):(uint64_t)x;xq=a*16384u;x2=(uint64_t)div_even((int64_t)(xq*xq),ERF_SCALE);term=xq;sum=(int64_t)term;for(n=1;n<=12;n++){term=(uint64_t)div_even((int64_t)(term*x2),ERF_SCALE);term=(uint64_t)div_even((int64_t)(term*(2u*n-1u)),(uint64_t)n*(2u*n+1u));sum+=(n&1u)?-(int64_t)term:(int64_t)term;}v=div_even(sum*(int64_t)ERF_TWO_OVER_SQRT_PI_Q30,ERF_SCALE);v=div_even(v,UINT64_C(1)<<14);if(x<0)v=-v;if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

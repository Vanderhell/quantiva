#include <stdbool.h>
#include <stdint.h>
#include "quantiva/q_log1p_q16.h"
static int64_t div_even(int64_t n, uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_log1p_q16(int32_t x,int32_t*out){int64_t z,term,sum,z2,result;unsigned n;if(!out||x < -32768||x>65536)return false;z=div_even((int64_t)x*(INT64_C(1)<<32),(uint64_t)(131072+x));z2=div_even(z*z,UINT64_C(1)<<32);term=z;sum=z;for(n=1;n<=24;++n){term=div_even(term*z2,UINT64_C(1)<<32);sum+=div_even(term,2u*n+1u);}result=div_even(2*sum,UINT64_C(1)<<16);if(result<INT32_MIN||result>INT32_MAX)return false;*out=(int32_t)result;return true;}

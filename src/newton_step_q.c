#include "quantiva/newton_step_q.h"
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)(d<0?-d:d);if(a>b-a||(a==b-a&&(q&1)))q+=((n<0)^(d<0))?-1:1;return q;}
bool quantiva_newton_step_q(int32_t x,int32_t f,int32_t df,int32_t*out){int64_t delta,v;if(!out||df==0)return false;delta=de((int64_t)f*65536,df);v=(int64_t)x-delta;if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

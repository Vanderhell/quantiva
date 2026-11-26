#include "quantiva/newton_interp3_q.h"
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_newton_interp3_q(int16_t c0,int16_t c1,int16_t c2,int16_t c3,uint32_t t,int16_t*out){int64_t x=t,v;if(!out||t>65536u)return false;
 v=de((int64_t)c3*(x-131072),65536)+c2;
 v=de(v*(x-65536),65536)+c1;
 v=de(v*x,65536)+c0;
 if(v<INT16_MIN||v>INT16_MAX)return false;
 *out=(int16_t)v;return true;}

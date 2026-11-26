#include "quantiva/newton_interp2_q.h"
#include <stddef.h>
static int64_t div_even(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_newton_interp2_q(int16_t c0,int16_t c1,int16_t c2,uint32_t t,int16_t*out){
 int64_t x=t,v;
 if(out==NULL||t>65536u)return false;
 v=(int64_t)c2*(x-65536);v=div_even(v,65536)+c1;
 v=div_even(v*x,65536)+c0;
 if(v<INT16_MIN||v>INT16_MAX)return false;
 *out=(int16_t)v;return true;
}

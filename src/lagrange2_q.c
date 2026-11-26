#include "quantiva/lagrange2_q.h"
#include <stddef.h>
static int64_t div_even(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_lagrange2_q(int16_t ym,int16_t y0,int16_t yp,uint32_t t,int16_t*out){
 int64_t x=t,x2=x*x,n,v;
 if(out==NULL||t>65536u)return false;
 n=(int64_t)ym*x*(x-65536)+(int64_t)y0*2*(65536LL*65536-x2)+(int64_t)yp*x*(x+65536);
 v=div_even(n,2LL*65536*65536);if(v<INT16_MIN||v>INT16_MAX)return false;
 *out=(int16_t)v;return true;
}

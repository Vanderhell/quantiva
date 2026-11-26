#include "quantiva/lagrange3_q.h"
#include <stddef.h>
static int64_t div_even(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_lagrange3_q(int16_t ym1,int16_t y0,int16_t y1,int16_t y2,uint32_t t,int16_t*out){
 int64_t a1=-2*(int64_t)ym1-3*(int64_t)y0+6*(int64_t)y1-y2;
 int64_t a2=3*(int64_t)ym1-6*(int64_t)y0+3*(int64_t)y1;
 int64_t a3=-(int64_t)ym1+3*(int64_t)y0-3*(int64_t)y1+y2,v;
 if(out==NULL||t>65536u)return false;
 v=div_even((a3*65536)*(int64_t)t,65536)+a2*65536;
 v=div_even(v*(int64_t)t,65536)+a1*65536;
 v=div_even(v*(int64_t)t,65536);
 v=div_even(v,6)+(int64_t)y0*65536;
 v=div_even(v,65536);if(v<INT16_MIN||v>INT16_MAX)return false;
 *out=(int16_t)v;return true;
}

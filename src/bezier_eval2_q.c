#include "quantiva/bezier_eval2_q.h"
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_bezier_eval2_q(int16_t p0,int16_t p1,int16_t p2,uint32_t t,int16_t*out){int64_t x=t,one=65536LL,n;if(!out||t>65536u)return false;n=(int64_t)p0*(one-x)*(one-x)+2*(int64_t)p1*x*(one-x)+(int64_t)p2*x*x;*out=(int16_t)de(n,one*one);return true;}

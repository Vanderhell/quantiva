#include "quantiva/poly_derivative_eval_q.h"
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_poly_derivative_eval_q(const int16_t*c,size_t n,uint32_t t,int32_t*out){int64_t v;size_t i;if(!c||!out||n<2||n>16||t>65536u)return false;v=(int64_t)(n-1)*c[n-1]*65536;for(i=n-1;i>1;i--)v=de(v*t,65536)+(int64_t)(i-1)*c[i-1]*65536;v=de(v,65536);if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

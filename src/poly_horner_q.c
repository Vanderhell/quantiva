#include "quantiva/poly_horner_q.h"
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_poly_horner_q(const int16_t*c,size_t n,uint32_t t,int16_t*out){int64_t v;size_t i;if(!c||!out||n==0||n>16||t>65536u)return false;v=(int64_t)c[n-1]*65536;for(i=n-1;i>0;i--)v=de(v*t,65536)+(int64_t)c[i-1]*65536;v=de(v,65536);if(v<INT16_MIN||v>INT16_MAX)return false;*out=(int16_t)v;return true;}

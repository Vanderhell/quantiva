#include "quantiva/chebyshev_eval_q.h"
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
bool quantiva_chebyshev_eval_q(const int16_t*c,size_t n,int32_t x,int32_t*out){int64_t b1=0,b2=0,bk,v;size_t k;if(!c||!out||n==0||n>16||x< -32768||x>32768)return false;for(k=n;k>1;k--){bk=(int64_t)c[k-1]*65536+de(2*(int64_t)x*b1,32768)-b2;b2=b1;b1=bk;}v=(int64_t)c[0]*65536+de((int64_t)x*b1,32768)-b2;v=de(v,65536);if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

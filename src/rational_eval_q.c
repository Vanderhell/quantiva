#include "quantiva/rational_eval_q.h"
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)(d<0?-d:d);if(a>b-a||(a==b-a&&(q&1)))q+=((n<0)^(d<0))?-1:1;return q;}
static int64_t eval(const int16_t*c,size_t n,int32_t x){int64_t v=(int64_t)c[n-1]*65536;for(size_t i=n-1;i>0;i--)v=de(v*x,32768)+(int64_t)c[i-1]*65536;return de(v,65536);}
bool quantiva_rational_eval_q(const int16_t*num,size_t nn,const int16_t*den,size_t nd,int32_t x,int16_t*out){int64_t a,b,q;if(!num||!den||!out||nn<1||nn>8||nd<1||nd>8||x< -32768||x>32768)return false;a=eval(num,nn,x);b=eval(den,nd,x);if(b==0)return false;q=de(a*32768,b);if(q<INT16_MIN||q>INT16_MAX)return false;*out=(int16_t)q;return true;}

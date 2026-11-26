#include "quantiva/bezier_eval3_q.h"
#include <stddef.h>
static int64_t de(int64_t n,int64_t d){int64_t q=n/d,r=n%d;uint64_t a=(uint64_t)(r<0?-r:r),b=(uint64_t)d;if(a>b-a||(a==b-a&&(q&1)))q+=n<0?-1:1;return q;}
static int64_t lerp(int64_t a,int64_t b,uint32_t t){return de(a*(int64_t)(65536u-t)+b*(int64_t)t,65536);}
bool quantiva_bezier_eval3_q(int16_t p0,int16_t p1,int16_t p2,int16_t p3,uint32_t t,int16_t*out){int64_t a,b,c,d,e,f;if(!out||t>65536u)return false;a=lerp(p0,p1,t);b=lerp(p1,p2,t);c=lerp(p2,p3,t);d=lerp(a,b,t);e=lerp(b,c,t);f=lerp(d,e,t);*out=(int16_t)f;return true;}

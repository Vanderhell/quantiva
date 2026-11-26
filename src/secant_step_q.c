#include "quantiva/secant_step_q.h"
#include <stddef.h>
bool quantiva_secant_step_q(int16_t x0,int16_t f0,int16_t x1,int16_t f1,int32_t*out){int64_t df=(int64_t)f1-f0,dx=(int64_t)x1-x0,n,q,r,v;uint64_t ar,ad;int step;if(!out||df==0)return false;n=(int64_t)f1*dx;q=n/df;r=n%df;v=(int64_t)x1-q;ar=(uint64_t)(r<0?-r:r);ad=(uint64_t)(df<0?-df:df);step=((n<0)^(df<0))?1:-1;if(ar>ad-ar||(ar==ad-ar&&(v&1)))v+=step;if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

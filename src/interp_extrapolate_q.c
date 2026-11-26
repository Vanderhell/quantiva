#include "quantiva/interp_extrapolate_q.h"
#include <stddef.h>
bool quantiva_interp_extrapolate_q(int16_t a,int16_t b,int32_t t,int32_t*out){int64_t n,q,r,v;uint64_t mag;if(!out)return false;n=((int64_t)b-a)*t;q=n/65536;r=n%65536;v=(int64_t)a+q;mag=(uint64_t)(r<0?-r:r);if(mag>32768u||(mag==32768u&&(v&1)))v+=n<0?-1:1;if(v<INT32_MIN||v>INT32_MAX)return false;*out=(int32_t)v;return true;}

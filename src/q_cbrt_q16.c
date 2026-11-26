#include <stdint.h>
#include "quantiva/q_cbrt_q16.h"
int32_t quantiva_q_cbrt_q16(int32_t x){uint64_t a=x<0?(uint64_t)(-(int64_t)x):(uint64_t)x;uint64_t target=a<<32;uint32_t lo=0,hi=2097153u,q;uint64_t cube,delta,threshold;while(lo+1u<hi){uint32_t m=lo+(hi-lo)/2u;uint64_t mm=(uint64_t)m*m;if(mm*m<=target)lo=m;else hi=m;}q=lo;cube=(uint64_t)q*q*q;delta=target-cube;threshold=12u*(uint64_t)q*q+6u*(uint64_t)q+1u;if(8u*delta>threshold||(8u*delta==threshold&&(q&1u)))++q;return x<0?-(int32_t)q:(int32_t)q;}

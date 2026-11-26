#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_db_from_ratio_q16.h"
#define SCALE (UINT64_C(1)<<30)
#define LN2_Q30 INT64_C(744261118)
#define TWENTY_OVER_LN10_Q24 INT64_C(145725047)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_db_from_ratio_q16(int32_t ratio,int32_t*out){uint32_t b;int e;uint64_t m,z,z2,term;int64_t sum,ln_q30,db;if(!out||ratio<=0)return false;b=0;for(uint32_t t=(uint32_t)ratio;t>1u;t>>=1)++b;e=(int)b-16;m=(uint64_t)(uint32_t)ratio<<(30u-b);z=(uint64_t)div_even((int64_t)((m-SCALE)*SCALE),m+SCALE);z2=(uint64_t)div_even((int64_t)(z*z),SCALE);term=z;sum=(int64_t)z;for(unsigned n=1;n<=24;n++){term=(uint64_t)div_even((int64_t)(term*z2),SCALE);sum+=div_even((int64_t)term,2u*n+1u);}ln_q30=(int64_t)e*LN2_Q30+2*sum;db=div_even(ln_q30*TWENTY_OVER_LN10_Q24,UINT64_C(1)<<38);if(db<INT32_MIN||db>INT32_MAX)return false;*out=(int32_t)db;return true;}

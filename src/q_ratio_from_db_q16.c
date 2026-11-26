#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_ratio_from_db_q16.h"
#define SCALE (UINT64_C(1)<<32)
#define LN2_Q40 INT64_C(762123384786)
#define LN10_Q40 INT64_C(2531719083691)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_ratio_from_db_q16(int32_t db,int32_t*out){int64_t xq,xq40,k,frac,term,sum,dq,rem,num;uint64_t val,den;int64_t res;if(!out)return false;if(db<=-7000000){*out=0;return true;}if(db>6553600)return false;dq=db/20;rem=db%20;num=dq*LN10_Q40+div_even(rem*LN10_Q40,20u);xq=div_even(num,UINT64_C(16777216));xq40=xq*256;k=xq40/LN2_Q40;if(xq40<0&&xq40%LN2_Q40) --k;frac=div_even(xq40-k*LN2_Q40,256u);term=(int64_t)SCALE;sum=term;for(unsigned n=1;n<=18;n++){if(n==1)term=frac;else term=div_even(term*frac,SCALE*n);sum+=term;}val=(uint64_t)sum;if(k>=16){unsigned sh=(unsigned)(k-16);if(sh>=32)return false;val<<=sh;}else{unsigned sh=(unsigned)(16-k);if(sh>=63)return false;den=UINT64_C(1)<<sh;val=(uint64_t)div_even((int64_t)val,den);}if(val>INT32_MAX)return false;res=(int64_t)val;*out=(int32_t)res;return true;}

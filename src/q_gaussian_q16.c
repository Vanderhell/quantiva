#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_gaussian_q16.h"
#define SCALE (UINT64_C(1)<<30)
#define INV_SQRT_2PI_Q30 UINT64_C(428361012)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_gaussian_q16(int32_t z,int32_t*out){uint64_t a,w,val;int64_t term,sum,prod;unsigned n,i;if(!out||z < -262144||z>262144)return false;a=z<0?(uint64_t)(-(int64_t)z):(uint64_t)z;w=(uint64_t)div_even((int64_t)(a*a),512u);term=(int64_t)SCALE;sum=term;for(n=1;n<=14;n++){term=div_even(-term*(int64_t)w,SCALE*n);sum+=term;}val=(uint64_t)sum;for(i=0;i<6;i++)val=(uint64_t)div_even((int64_t)(val*val),SCALE);prod=(int64_t)(val*INV_SQRT_2PI_Q30);prod=div_even(prod,UINT64_C(1)<<44);if(prod<0||prod>INT32_MAX)return false;*out=(int32_t)prod;return true;}

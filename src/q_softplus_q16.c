#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_softplus_q16.h"
#define SCALE (UINT64_C(1)<<30)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
static uint64_t exp_neg_q30(uint64_t raw){uint64_t w=raw*256u,val;int64_t term=(int64_t)SCALE,sum=term;unsigned n,i;for(n=1;n<=14;n++){term=div_even(-term*(int64_t)w,SCALE*n);sum+=term;}val=(uint64_t)sum;for(i=0;i<6;i++)val=(uint64_t)div_even((int64_t)(val*val),SCALE);return val;}
static uint64_t log1p_q30(uint64_t y){uint64_t z=(uint64_t)div_even((int64_t)(y*SCALE),2*SCALE+y),z2=(uint64_t)div_even((int64_t)(z*z),SCALE),term=z;int64_t sum=(int64_t)z;unsigned n;for(n=1;n<=24;n++){term=(uint64_t)div_even((int64_t)(term*z2),SCALE);sum+=div_even((int64_t)term,2u*n+1u);}return (uint64_t)(2*sum);}
bool quantiva_q_softplus_q16(int32_t x,int32_t*out){uint64_t a;int64_t q30,q16;if(!out||x < -524288||x>524288)return false;a=x<0?(uint64_t)(-(int64_t)x):(uint64_t)x;if(x<=0)q30=(int64_t)log1p_q30(exp_neg_q30(a));else q30=(int64_t)((uint64_t)x*16384u)+(int64_t)log1p_q30(exp_neg_q30(a));q16=div_even(q30,UINT64_C(1)<<14);if(q16<INT32_MIN||q16>INT32_MAX)return false;*out=(int32_t)q16;return true;}

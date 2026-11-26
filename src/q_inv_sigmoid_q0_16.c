#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_inv_sigmoid_q0_16.h"
#define SCALE (UINT64_C(1)<<30)
#define LN2_Q30 INT64_C(744261118)
static int64_t div_even(int64_t n,uint64_t d){bool neg=n<0;uint64_t m=neg?(uint64_t)(-n):(uint64_t)n;uint64_t q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return neg?-(int64_t)q:(int64_t)q;}
bool quantiva_q_inv_sigmoid_q0_16(uint16_t p,int32_t*out){uint32_t q,r,k=0;uint64_t den,m,z,z2,term;int64_t sum,logm,v,res;if(!out||p==0)return false;if(p<32768u){q=65536u-p;r=p;}else{q=p;r=65536u-p;}while(((uint64_t)r<<(k+1u))<=q)++k;den=(uint64_t)r<<k;m=(uint64_t)div_even((int64_t)((uint64_t)q*SCALE),den);z=(uint64_t)div_even((int64_t)((m-SCALE)*SCALE),m+SCALE);z2=(uint64_t)div_even((int64_t)(z*z),SCALE);term=z;sum=(int64_t)z;for(unsigned n=1;n<=24;n++){term=(uint64_t)div_even((int64_t)(term*z2),SCALE);sum+=div_even((int64_t)term,2u*n+1u);}logm=2*sum;v=(int64_t)k*LN2_Q30+logm;if(p<32768u)v=-v;res=div_even(v,UINT64_C(1)<<14);if(res<INT32_MIN||res>INT32_MAX)return false;*out=(int32_t)res;return true;}

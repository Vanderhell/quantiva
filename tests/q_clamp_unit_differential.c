#include <stdint.h>
#include <stdio.h>
#include <quantiva/control_output_clamp_i32.h>
static uint32_t s=578;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int comp(int32_t x,unsigned f,int32_t*y){int64_t unit=INT64_C(1)<<f;int32_t lo=(int32_t)-unit,hi=unit>INT32_MAX?INT32_MAX:(int32_t)unit;return quantiva_control_output_clamp_i32(x,lo,hi,y);}static int32_t ref(int32_t x,unsigned f){int64_t u=INT64_C(1)<<f,lo=-u,hi=u>INT32_MAX?INT32_MAX:u;return x<lo?(int32_t)lo:x>hi?(int32_t)hi:x;}
int main(void){int32_t x,y;unsigned f,i;const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(f=0;f<32;f++)for(i=0;i<7;i++){x=e[i];if(!comp(x,f,&y)||y!=ref(x,f))return 1;}for(i=0;i<500000;i++){x=(int32_t)rng();f=rng()%32;if(!comp(x,f,&y)||y!=ref(x,f))return 2;if(comp(y,f,&y)==0||y!=ref(y,f))return 3;}puts("f=0..31 endpoint bounds + 500k full-width idempotent clamp composition PASS");return 0;}

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/q_convert_sat.h>
static uint32_t s=569;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(int32_t x,unsigned f){uint64_t m=x<0?(uint64_t)(-(int64_t)x):(uint64_t)x,d=UINT64_C(1)<<f,q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return x<0?-(int64_t)q:(int64_t)q;}static int32_t ref(int32_t x,unsigned a,unsigned b){int64_t y=b>=a?(int64_t)x*(INT64_C(1)<<(b-a)):even(x,a-b);return y>INT32_MAX?INT32_MAX:y<INT32_MIN?INT32_MIN:(int32_t)y;}
int main(void){int32_t x,y;unsigned a,b,i;for(a=0;a<32;a++)for(b=0;b<32;b++)for(x=INT16_MIN;x<=INT16_MAX;x+=31){if(!quantiva_q_convert_sat(x,a,b,&y)||y!=ref(x,a,b))return 1;}for(i=0;i<500000;i++){x=(int32_t)rng();a=rng()%32;b=rng()%32;if(!quantiva_q_convert_sat(x,a,b,&y)||y!=ref(x,a,b))return 2;} {int32_t snt=44;if(quantiva_q_convert_sat(0,32,0,&snt)||snt!=44||quantiva_q_convert_sat(0,0,0,NULL))return 3;}puts("~2.1M int16 format cases + 500k full-width saturating conversion differential PASS");return 0;}

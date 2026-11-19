#include "../include/pc_lagrange3_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=869123;static uint32_t rnd(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),r=a-q;int64_t v=(int64_t)q;if(r>0.5L||(r==0.5L&&(v&1)))v++;return x<0?-v:v;}
static long double ref(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t ti){long double x=(long double)ti/65536.0L;return -(long double)a*x*(x-1)*(x-2)/6+(long double)b*(x+1)*(x-1)*(x-2)/2-(long double)c*(x+1)*x*(x-2)/2+(long double)d*(x+1)*x*(x-1)/6;}
static void check(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t t){int16_t out=123;int64_t v=re(ref(a,b,c,d,t));if(v<INT16_MIN||v>INT16_MAX)assert(!pc_lagrange3_q(a,b,c,d,t,&out)&&out==123);else {assert(pc_lagrange3_q(a,b,c,d,t,&out));assert(llabs((long long)out-v)<=1);}}
int main(void){assert(!pc_lagrange3_q(0,0,0,0,65537,0));
 for(int a=-3;a<=3;a++)for(int b=-3;b<=3;b++)for(int c=-3;c<=3;c++)for(int d=-3;d<=3;d++)for(uint32_t t=0;t<=65536;t+=1024)check((int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,t);
 for(int i=0;i<300000;i++)check((int16_t)rnd(),(int16_t)rnd(),(int16_t)rnd(),(int16_t)rnd(),rnd()%65537u);
 puts("PASS reduced exhaustive grid plus 300000 seeded full-width cases");return 0;}

#include "../include/pc_poly_eval2_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=881123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,uint32_t t){int16_t o=77;long double x=(long double)t/65536.0L;int64_t q=re(a+b*x+c*x*x);if(q<INT16_MIN||q>INT16_MAX)assert(!pc_poly_eval2_q(a,b,c,t,&o)&&o==77);else assert(pc_poly_eval2_q(a,b,c,t,&o)&&o==q);}
int main(void){assert(!pc_poly_eval2_q(1,2,3,65537,0));for(int a=-32;a<=32;a++)for(int b=-32;b<=32;b++)for(int c=-32;c<=32;c++)for(uint32_t t=0;t<=65536;t+=128)ck((int16_t)a,(int16_t)b,(int16_t)c,t);for(int i=0;i<400000;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);ck(INT16_MIN,INT16_MAX,INT16_MAX,65536);puts("PASS reduced exhaustive +400000 seeded full-width cases");return 0;}

#include "quantiva/poly_eval2_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=881123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,uint32_t t){int16_t o=77;long double x=(long double)t/65536.0L;int64_t q=re(a+b*x+c*x*x);if(q<INT16_MIN||q>INT16_MAX)assert(!quantiva_poly_eval2_q(a,b,c,t,&o)&&o==77);else assert(quantiva_poly_eval2_q(a,b,c,t,&o)&&o==q);}
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=2,step=1,random_cases=1000;const uint32_t tstep=4096;
#else
 const int bound=32,step=1,random_cases=400000;const uint32_t tstep=128;
#endif
 assert(!quantiva_poly_eval2_q(1,2,3,65537,0));for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int c=-bound;c<=bound;c+=step)for(uint32_t t=0;t<=65536;t+=tstep)ck((int16_t)a,(int16_t)b,(int16_t)c,t);for(int i=0;i<random_cases;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);ck(INT16_MIN,INT16_MAX,INT16_MAX,65536);puts("PASS systematic polynomial grid + deterministic seeded cases");return 0;}

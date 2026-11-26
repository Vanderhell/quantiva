#include "quantiva/bezier_eval2_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=872123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
int main(void){int count=0;
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=2,step=1,random_cases=1000;const uint32_t tstep=4096;
#else
 const int bound=8,step=1,random_cases=300000;const uint32_t tstep=128;
#endif
 int16_t o=9;assert(!quantiva_bezier_eval2_q(1,2,3,65537,&o)&&o==9);assert(!quantiva_bezier_eval2_q(1,2,3,0,0));for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int c=-bound;c<=bound;c+=step)for(uint32_t t=0;t<=65536;t+=tstep){long double x=(long double)t/65536.0L;int64_t ref=re((1-x)*(1-x)*a+2*x*(1-x)*b+x*x*c);int lo=a<b?(a<c?a:c):(b<c?b:c),hi=a>b?(a>c?a:c):(b>c?b:c);assert(quantiva_bezier_eval2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&o)&&o==ref);assert(o>=lo&&o<=hi);count++;}for(int i=0;i<random_cases;i++){int16_t a=(int16_t)r(),b=(int16_t)r(),c=(int16_t)r();uint32_t t=r()%65537u;long double x=(long double)t/65536.0L;int64_t ref=re((1-x)*(1-x)*a+2*x*(1-x)*b+x*x*c);int lo=a<b?(a<c?a:c):(b<c?b:c),hi=a>b?(a>c?a:c):(b>c?b:c);assert(quantiva_bezier_eval2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&o)&&o==ref);assert(o>=lo&&o<=hi);}printf("PASS systematic grid=%d + deterministic seeded cases\n",count);return 0;}

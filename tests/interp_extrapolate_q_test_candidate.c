#include <quantiva/interp_extrapolate_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=880123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int32_t t){int32_t out=33;long double ref=(long double)a+((int32_t)b-a)*(long double)t/65536.0L;int64_t q=re(ref);if(q<INT32_MIN||q>INT32_MAX)assert(!quantiva_interp_extrapolate_q(a,b,t,&out)&&out==33);else if(!quantiva_interp_extrapolate_q(a,b,t,&out)||out!=q){printf("bad %d %d %ld got%ld ref%lld\n",a,b,(long)t,(long)out,(long long)q);exit(1);}}
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=2,step=1,random_cases=1000;const int32_t tstep=8192;
#else
 const int bound=32,step=1,random_cases=400000;const int32_t tstep=1024;
#endif
 int32_t edge;assert(quantiva_interp_extrapolate_q(INT16_MIN,INT16_MAX,INT32_MIN,&edge)&&edge==INT32_MIN);assert(quantiva_interp_extrapolate_q(INT16_MAX,INT16_MIN,INT32_MIN,&edge)&&edge==INT32_MAX);assert(!quantiva_interp_extrapolate_q(0,1,0,0));ck(INT16_MIN,INT16_MAX,INT32_MIN);ck(INT16_MAX,INT16_MIN,INT32_MAX);for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int t=-131072;t<=131072;t+=tstep)ck((int16_t)a,(int16_t)b,t);for(int i=0;i<random_cases;i++)ck((int16_t)r(),(int16_t)r(),(int32_t)r());puts("PASS systematic interpolation grid + deterministic full-width seeded cases");return 0;}

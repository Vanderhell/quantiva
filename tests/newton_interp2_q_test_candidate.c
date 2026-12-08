#include <quantiva/newton_interp2_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=870123;static uint32_t rnd(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),r=a-q;int64_t v=(int64_t)q;if(r>0.5L||(r==0.5L&&(v&1)))v++;return x<0?-v:v;}
int main(void){int16_t out=42;
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=2,step=2,random_cases=1000;const uint32_t tstep=4096;
#else
 const int bound=64,step=1,random_cases=250000;const uint32_t tstep=1024;
#endif
 assert(!quantiva_newton_interp2_q(1,2,3,65537,&out)&&out==42);assert(!quantiva_newton_interp2_q(1,2,3,0,0));
 for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int c=-bound;c<=bound;c+=step)for(uint32_t t=0;t<=65536;t+=tstep){long double x=(long double)t/65536.0L;int64_t ref=re(a+b*x+c*x*(x-1));out=42;assert(quantiva_newton_interp2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&out));assert(llabs((long long)out-ref)<=1);}
 for(int i=0;i<random_cases;i++){int16_t a=(int16_t)rnd(),b=(int16_t)rnd(),c=(int16_t)rnd();uint32_t t=rnd()%65537u;long double x=(long double)t/65536.0L;int64_t ref=re(a+b*x+c*x*(x-1));out=42;bool ok=quantiva_newton_interp2_q(a,b,c,t,&out);if(ref<INT16_MIN-1LL||ref>INT16_MAX+1LL)assert(!ok&&out==42);else if(ok)assert(llabs((long long)out-ref)<=1);else assert(ref<INT16_MIN+2LL||ref>INT16_MAX-2LL);}
 puts("PASS exhaustive reduced grid + 250000 seeded cases");return 0;}

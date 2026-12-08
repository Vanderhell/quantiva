#include <quantiva/newton_interp3_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=871123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t t){long double x=(long double)t/65536.0L;int64_t v=re(a+b*x+c*x*(x-1)+d*x*(x-1)*(x-2));int16_t o=7;bool ok=quantiva_newton_interp3_q(a,b,c,d,t,&o);if(v<INT16_MIN-1LL||v>INT16_MAX+1LL)assert(!ok&&o==7);else if(ok)assert(llabs((long long)o-v)<=2);else assert(v<INT16_MIN+3LL||v>INT16_MAX-3LL);}
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=1,step=1,random_cases=1000;const uint32_t tstep=4096;
#else
 const int bound=16,step=1,random_cases=200000;const uint32_t tstep=2048;
#endif
 assert(!quantiva_newton_interp3_q(0,0,0,0,65537,0));for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int c=-bound;c<=bound;c+=step)for(int d=-bound;d<=bound;d+=step)for(uint32_t t=0;t<=65536;t+=tstep)ck((int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,t);for(int i=0;i<random_cases;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);puts("PASS systematic grid + deterministic full-width seeded cases");return 0;}

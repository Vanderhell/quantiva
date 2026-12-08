#include <quantiva/lagrange2_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=868123;static uint32_t rnd(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t round_even(long double x){long double f=fabsl(x),q=floorl(f),r=f-q;int64_t v=(int64_t)q;if(r>0.5L||(r==0.5L&&(v&1)))v++;return x<0?-v:v;}
int main(void){int checked=0,overflow=0;int16_t out=123;
#ifdef QUANTIVA_EMBEDDED_TEST
 const int bound=2,step=2;const uint32_t tstep=4096;const int random_cases=5000;
#else
 const int bound=16,step=1;const uint32_t tstep=257;const int random_cases=250000;
#endif
 assert(!quantiva_lagrange2_q(0,0,0,65537,&out)&&out==123);assert(!quantiva_lagrange2_q(0,0,0,0,0));
 for(int a=-bound;a<=bound;a+=step)for(int b=-bound;b<=bound;b+=step)for(int c=-bound;c<=bound;c+=step)for(uint32_t t=0;t<=65536;t+=tstep){
  long double x=(long double)t/65536.0L,v=(long double)a*x*(x-1)/2+(long double)b*(1-x*x)+(long double)c*x*(x+1)/2;int64_t ref=round_even(v);
  out=123;if(ref<INT16_MIN||ref>INT16_MAX){assert(!quantiva_lagrange2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&out)&&out==123);overflow++;}
  else {assert(quantiva_lagrange2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&out));assert(out==ref);checked++;}
 }
 for(int i=0;i<random_cases;i++){int16_t a=(int16_t)rnd(),b=(int16_t)rnd(),c=(int16_t)rnd();uint32_t t=rnd()%65537u;out=123;long double x=(long double)t/65536.0L,v=(long double)a*x*(x-1)/2+(long double)b*(1-x*x)+(long double)c*x*(x+1)/2;int64_t ref=round_even(v);
  if(ref<INT16_MIN||ref>INT16_MAX)assert(!quantiva_lagrange2_q(a,b,c,t,&out)&&out==123);else assert(quantiva_lagrange2_q(a,b,c,t,&out)&&out==ref);
 }
 printf("PASS systematic sweep valid=%d overflow=%d; seeded=250000\n",checked,overflow);return 0;
}

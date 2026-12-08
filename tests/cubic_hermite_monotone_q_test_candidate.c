#include <stddef.h>
#include <quantiva/cubic_hermite_monotone_q.h>
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t rng=0x866c0deu;
static uint32_t next_u(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_HERMITE_CASES 4
#define QUANTIVA_HERMITE_T_STEP 256u
#define QUANTIVA_HERMITE_RANDOM_CASES 10000
#else
#define QUANTIVA_HERMITE_CASES 120
#define QUANTIVA_HERMITE_T_STEP 1u
#define QUANTIVA_HERMITE_RANDOM_CASES 100000
#endif
static int64_t even_round(long double x){long double f=x<0?-x:x; int64_t q=(int64_t)f; long double r=f-q; if(r>0.5L||(r==0.5L&&(q&1)))q++;return x<0?-q:q;}
static long double ideal(int16_t a,int16_t b,int32_t ma,int32_t mb,uint32_t ti){
 long double y0=a,y1=b,m0=ma,m1=mb,d;
 if(y1<y0){y0=-y0;y1=-y1;m0=-m0;m1=-m1;}
 d=y1-y0;
 if(d==0){m0=m1=0;}else{
  long double lim=3*d,s;
  if(m0<0)m0=0;
  if(m1<0)m1=0;
  if(m0>lim)m0=lim;
  if(m1>lim)m1=lim;
  s=m0+m1;if(s>lim){m0=(long double)((int64_t)(lim*m0/s));m1=lim-m0;}
 }
 {long double t=(long double)ti/65536.0L,t2=t*t,t3=t2*t;
  long double v=y0+m0*(t-2*t2+t3)+d*(3*t2-2*t3)+m1*(t3-t2);
  return b<a?-v:v;}
}
int main(void){
 int cases=0; int64_t maxerr=0;
 assert(!quantiva_cubic_hermite_monotone_q(0,1,0,0,65537,NULL));
 {int16_t out; assert(!quantiva_cubic_hermite_monotone_q(0,1,0,0,65537,&out)); assert(!quantiva_cubic_hermite_monotone_q(0,1,0,0,1,NULL));}
 for(int k=0;k<QUANTIVA_HERMITE_CASES;k++){
  int16_t a=(int16_t)next_u(), b=(int16_t)next_u();
  int32_t ma=(int32_t)next_u(),mb=(int32_t)next_u();
  int direction=b>=a?1:-1, prev=0;
  for(uint32_t t=0;t<=65536;t+=QUANTIVA_HERMITE_T_STEP){
   int16_t out; assert(quantiva_cubic_hermite_monotone_q(a,b,ma,mb,t,&out));
   assert(out>= (a<b?a:b) && out<= (a>b?a:b));
   if(t){assert(direction>0?out>=prev:out<=prev);}
   {int64_t err=(int64_t)out-even_round(ideal(a,b,ma,mb,t));if(err<0)err=-err;if(err>maxerr)maxerr=err;}
   if(t==0)assert(out==a);
   if(t==65536)assert(out==b);
   prev=out;cases++;
  }
 }
 for(int i=0;i<QUANTIVA_HERMITE_RANDOM_CASES;i++){
  int16_t a=(int16_t)next_u(),b=(int16_t)next_u(),out;
  int32_t ma=(int32_t)next_u(),mb=(int32_t)next_u();uint32_t t=next_u()%65537u;
  assert(quantiva_cubic_hermite_monotone_q(a,b,ma,mb,t,&out));
  assert(out>=(a<b?a:b)&&out<=(a>b?a:b));
  {int64_t err=(int64_t)out-even_round(ideal(a,b,ma,mb,t));if(err<0)err=-err;if(err>maxerr)maxerr=err;}
 }
 {int16_t out;assert(quantiva_cubic_hermite_monotone_q(INT16_MIN,INT16_MAX,INT32_MIN,INT32_MAX,32768,&out));}
 printf("PASS systematic-t=%d seeded=%d max ideal error=%lld Q15 LSB\n",cases,QUANTIVA_HERMITE_RANDOM_CASES,(long long)maxerr);
 return 0;
}

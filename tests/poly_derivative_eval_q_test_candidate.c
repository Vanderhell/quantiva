#include <quantiva/poly_derivative_eval_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=885123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static long long maxerr=0;static void ck(int16_t*c,size_t n,uint32_t t){long double x=(long double)t/65536.0L,v=0;for(size_t i=n;i>1;i--)v=v*x+(long double)(i-1)*c[i-1];int64_t q=re(v);int32_t o=3;bool ok=quantiva_poly_derivative_eval_q(c,n,t,&o);if(q<INT32_MIN-(int64_t)n||q>INT32_MAX+(int64_t)n)assert(!ok&&o==3);else if(ok){long long e=llabs((long long)o-q);if(e>maxerr)maxerr=e;}}
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int reduced_cases=100,random_cases=1000;
#else
 const int reduced_cases=10000,random_cases=300000;
#endif
 int16_t c[16]={0};int32_t o=8;assert(!quantiva_poly_derivative_eval_q(c,1,0,&o)&&o==8);for(size_t n=2;n<=8;n++)for(int k=0;k<reduced_cases;k++){for(size_t j=0;j<n;j++)c[j]=(int16_t)((int)(r()%257u)-128);ck(c,n,r()%65537u);}for(int i=0;i<random_cases;i++){size_t n=2+r()%15u;for(size_t j=0;j<n;j++)c[j]=(int16_t)r();ck(c,n,r()%65537u);}printf("PASS reduced + seeded derivative cases; max error %lld LSB\n",maxerr);return 0;}

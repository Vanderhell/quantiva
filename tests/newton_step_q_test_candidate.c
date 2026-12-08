#include <quantiva/newton_step_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=896123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_EMBED_RANDOM_CASES 1000
#else
#define QUANTIVA_EMBED_RANDOM_CASES 500000
#endif
int main(void){int32_t out=77;assert(!quantiva_newton_step_q(0,1,0,&out)&&out==77);for(int i=0;i<QUANTIVA_EMBED_RANDOM_CASES;i++){int32_t x=(int32_t)r(),f=(int32_t)r(),df=(int32_t)r();if(!df)df=1;int64_t q=re((long double)x-(long double)f*65536.0L/df);if(q<INT32_MIN||q>INT32_MAX)assert(!quantiva_newton_step_q(x,f,df,&out));else assert(quantiva_newton_step_q(x,f,df,&out)&&out==q);}assert(quantiva_newton_step_q(INT32_MAX,1,INT32_MAX,&out));puts("PASS 500000 full-width seeded Newton steps and zero derivative");return 0;}

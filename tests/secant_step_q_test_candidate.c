#include <quantiva/secant_step_q.h>
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=897123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_EMBED_RANDOM_CASES 1000
#else
#define QUANTIVA_EMBED_RANDOM_CASES 500000
#endif
int main(void){int32_t o=17;assert(!quantiva_secant_step_q(0,1,1,1,&o)&&o==17);for(int i=0;i<QUANTIVA_EMBED_RANDOM_CASES;i++){int16_t x0=(int16_t)r(),f0=(int16_t)r(),x1=(int16_t)r(),f1=(int16_t)r();if(f0==f1)continue;int64_t q=re((long double)x1-(long double)f1*((int32_t)x1-x0)/((int32_t)f1-f0));if(q<INT32_MIN||q>INT32_MAX)assert(!quantiva_secant_step_q(x0,f0,x1,f1,&o));else assert(quantiva_secant_step_q(x0,f0,x1,f1,&o)&&o==q);}assert(quantiva_secant_step_q(INT16_MIN,INT16_MIN,INT16_MAX,INT16_MAX,&o));puts("PASS up to 500000 full-width seeded secant cases + parallel residual rejection");return 0;}

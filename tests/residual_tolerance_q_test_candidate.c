#include <quantiva/residual_tolerance_q.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=900123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int oracle(int32_t x,uint32_t t){int64_t w=x;uint64_t m=(uint64_t)(w<0?-w:w);return m<=t;}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_EMBED_RANDOM_CASES 1000
#else
#define QUANTIVA_EMBED_RANDOM_CASES 500000
#endif
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int xstep=1024,random_cases=1000;const uint32_t tstep=4096u;
#else
 const int xstep=1,random_cases=500000;const uint32_t tstep=257u;
#endif
 for(int x=-32768;x<=32767;x+=xstep){for(uint32_t t=0;t<=32768;t+=tstep){assert(quantiva_residual_tolerance_q(x,t)==oracle(x,t));}}assert(!quantiva_residual_tolerance_q(INT32_MIN,UINT32_C(0x7fffffff)));assert(quantiva_residual_tolerance_q(INT32_MIN,UINT32_C(0x80000000)));assert(quantiva_residual_tolerance_q(INT32_MIN,UINT32_MAX));assert(quantiva_residual_tolerance_q(INT32_MAX,UINT32_C(0x80000000)));for(int i=0;i<random_cases;i++){int32_t x=(int32_t)r();uint32_t t=r();assert(quantiva_residual_tolerance_q(x,t)==oracle(x,t));}puts("PASS systematic sweep + deterministic full-width cases and int32 boundaries");return 0;}

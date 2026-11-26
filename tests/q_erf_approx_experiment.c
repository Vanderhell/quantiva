#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "quantiva/q_erf_approx_q16.h"
static uint32_t s=586;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
#ifndef QUANTIVA_TEST_RANDOM_CASES
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_TEST_RANDOM_CASES 100u
#else
#define QUANTIVA_TEST_RANDOM_CASES 1000000u
#endif
#endif
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_SWEEP_STEP 1024
#else
#define QUANTIVA_SWEEP_STEP 1
#endif
#ifdef QUANTIVA_EMBEDDED_TEST
int main(void){const int32_t x[]={-65536,-32768,-1,0,1,32768,65536};const int32_t expected[]={-55227,-34111,-1,0,1,34111,55227};int32_t y=77;unsigned i;for(i=0;i<7;i++)if(!quantiva_q_erf_approx_q16(x[i],&y)||y!=expected[i])return 1;y=77;if(quantiva_q_erf_approx_q16(-65537,&y)||y!=77||quantiva_q_erf_approx_q16(65537,&y)||y!=77||quantiva_q_erf_approx_q16(0,0))return 2;puts("boundary vector table vs independent host-erf reference; invalid atomicity PASS");return 0;}
#else
int main(void){int32_t x,y,prev=INT32_MIN;int64_t ref,e,me=0;uint32_t i;for(x=-65536;x<=65536;x+=QUANTIVA_SWEEP_STEP){if(!quantiva_q_erf_approx_q16(x,&y))return 1;if(x>-65536&&y<prev)return 2;prev=y;ref=even(erfl((long double)x/65536.0L)*65536.0L);e=llabs((long long)y-ref);if(e>me)me=e;if(e>1)return 3;}for(i=0;i<QUANTIVA_TEST_RANDOM_CASES;i++){x=(int32_t)(rng()%131073u)-65536;if(!quantiva_q_erf_approx_q16(x,&y))return 4;ref=even(erfl((long double)x/65536.0L)*65536.0L);if(llabs((long long)y-ref)>1)return 5;}y=99;if(quantiva_q_erf_approx_q16(65537,&y)||y!=99||quantiva_q_erf_approx_q16(0,0))return 6;printf("exhaustive 131,073 +1M long-double differential PASS; max error %lld LSB; monotonic PASS\\n",(long long)me);return 0;}
#endif

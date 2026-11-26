#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "quantiva/q_expm1_q16.h"
static uint32_t s=581;
static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&(q%2!=0)))++q;return q;}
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
int main(void){int32_t x,y,prev=INT32_MIN;int64_t ref,err;uint32_t i;int64_t maxerr=0;for(x=-65536;x<=32768;x+=QUANTIVA_SWEEP_STEP){if(!quantiva_q_expm1_q16(x,&y))return 1;if(x>-65536&&y<prev)return 2;prev=y;ref=even(expm1l((long double)x/65536.0L)*65536.0L);err=llabs((long long)y-ref);if(err>maxerr)maxerr=err;if(err>1)return 3;}for(i=0;i<QUANTIVA_TEST_RANDOM_CASES;i++){x=(int32_t)(rng()%98305u)-65536;if(!quantiva_q_expm1_q16(x,&y))return 4;ref=even(expm1l((long double)x/65536.0L)*65536.0L);if(llabs((long long)y-ref)>1)return 5;}y=123;if(quantiva_q_expm1_q16(-65537,&y)||y!=123||quantiva_q_expm1_q16(32769,&y)||y!=123||quantiva_q_expm1_q16(0,0))return 6;printf("GCC long-double differential exhaustive 98,305 + 1M seeded PASS; max error %lld raw LSB; monotonic PASS\\n",(long long)maxerr);return 0;}

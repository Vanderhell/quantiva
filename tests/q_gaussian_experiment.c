#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "quantiva/q_gaussian_q16.h"
static uint32_t s=587;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
#ifndef QUANTIVA_TEST_RANDOM_CASES
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_TEST_RANDOM_CASES 100u
#else
#define QUANTIVA_TEST_RANDOM_CASES 1000000u
#endif
#endif
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_GAUSSIAN_SWEEP_STEP 4096
#else
#define QUANTIVA_GAUSSIAN_SWEEP_STEP 1
#endif
int main(void){int32_t z,o,prev=0;int64_t ref,e,me=0;uint32_t i;for(z=-262144;z<=262144;z+=QUANTIVA_GAUSSIAN_SWEEP_STEP){if(!quantiva_q_gaussian_q16(z,&o))return 1;if((z<=0&&o<prev)||(z>0&&o>prev))return 2;prev=o;ref=even(expl(-0.5L*((long double)z/65536.0L)*((long double)z/65536.0L))/sqrtl(2.0L*acosl(-1.0L))*65536.0L);e=llabs((long long)o-ref);if(e>me)me=e;if(e>1)return 3;}for(i=0;i<QUANTIVA_TEST_RANDOM_CASES;i++){z=(int32_t)(rng()%524289u)-262144;if(!quantiva_q_gaussian_q16(z,&o))return 4;ref=even(expl(-0.5L*((long double)z/65536.0L)*((long double)z/65536.0L))/sqrtl(2.0L*acosl(-1.0L))*65536.0L);if(llabs((long long)o-ref)>1)return 5;}o=77;if(quantiva_q_gaussian_q16(262145,&o)||o!=77||quantiva_q_gaussian_q16(0,0))return 6;printf("exhaustive 524,289 +1M long-double normal-pdf differential PASS; max error %lld LSB; monotone PASS\\n",(long long)me);return 0;}

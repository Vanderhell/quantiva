#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <quantiva/q_softplus_q16.h>
static uint32_t s=589;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
static int64_t ref(int32_t x){long double v=(long double)x/65536.0L;return even((v>0?v+log1pl(expl(-v)):log1pl(expl(v)))*65536.0L);}
#ifndef QUANTIVA_TEST_RANDOM_CASES
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_TEST_RANDOM_CASES 100u
#else
#define QUANTIVA_TEST_RANDOM_CASES 1000000u
#endif
#endif
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_SOFTPLUS_SWEEP_STEP 8192
#else
#define QUANTIVA_SOFTPLUS_SWEEP_STEP 1
#endif
int main(void){int32_t x,o,prev=-1;int64_t e,me=0;uint32_t i;for(x=-524288;x<=524288;x+=QUANTIVA_SOFTPLUS_SWEEP_STEP){if(!quantiva_q_softplus_q16(x,&o))return 1;if(o<prev)return 2;prev=o;e=llabs((long long)o-ref(x));if(e>me)me=e;if(e>1)return 3;}for(i=0;i<QUANTIVA_TEST_RANDOM_CASES;i++){x=(int32_t)(rng()%1048577u)-524288;if(!quantiva_q_softplus_q16(x,&o)||llabs((long long)o-ref(x))>1)return 4;}o=77;if(quantiva_q_softplus_q16(524289,&o)||o!=77||quantiva_q_softplus_q16(0,0))return 5;printf("systematic Q16.16 grid + deterministic long-double softplus differential PASS; max error %lld LSB; monotonic PASS\\n",(long long)me);return 0;}

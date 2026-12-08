#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <quantiva/q_cbrt_q16.h>
static uint32_t s=583;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
static int check(int32_t x){int32_t y=quantiva_q_cbrt_q16(x);int64_t ref=even(cbrtl((long double)x/65536.0L)*65536.0L);if(y!=ref){printf("mismatch %ld got %ld ref %lld\\n",(long)x,(long)y,(long long)ref);return 0;}if(x!=INT32_MIN && quantiva_q_cbrt_q16(-x)!=-y){printf("oddness %ld\\n",(long)x);return 0;}return 1;}
#ifndef QUANTIVA_TEST_RANDOM_CASES
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_TEST_RANDOM_CASES 100u
#else
#define QUANTIVA_TEST_RANDOM_CASES 1000000u
#endif
#endif
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_INT16_STEP 1024
#else
#define QUANTIVA_INT16_STEP 1
#endif
int main(void){int32_t x;uint32_t i;for(x=-32768;x<32768;x+=QUANTIVA_INT16_STEP)if(!check(x))return 1;for(i=0;i<9;i++){const int32_t e[]={INT32_MIN,INT32_MIN+1,-65536,-1,0,1,65536,INT32_MAX-1,INT32_MAX};if(!check(e[i]))return 2;}for(i=0;i<QUANTIVA_TEST_RANDOM_CASES;i++)if(!check((int32_t)rng()))return 3;puts("GCC exact-rounded cbrtl differential exhaustive int16 + endpoints + 1M seeded PASS");return 0;}

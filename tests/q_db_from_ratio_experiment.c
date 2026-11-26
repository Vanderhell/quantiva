#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "quantiva/q_db_from_ratio_q16.h"
static uint32_t s=595;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
static int check(int32_t x){int32_t y=0;int64_t ref=even(20.0L*log10l((long double)x/65536.0L)*65536.0L);return quantiva_q_db_from_ratio_q16(x,&y)&&llabs((long long)y-ref)<=1;}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_DB_RATIO_STEP 1024
#define QUANTIVA_DB_RATIO_RANDOM 100u
#else
#define QUANTIVA_DB_RATIO_STEP 1
#define QUANTIVA_DB_RATIO_RANDOM 1000000u
#endif
int main(void){int32_t x,o=91;uint32_t i;for(x=1;x<32768;x+=QUANTIVA_DB_RATIO_STEP)if(!check(x))return 1;const int32_t e[]={1,2,3,32767,32768,32769,65535,65536,65537,131072,INT32_MAX-1,INT32_MAX};for(i=0;i<12;i++)if(!check(e[i]))return 2;for(i=0;i<QUANTIVA_DB_RATIO_RANDOM;i++){x=(int32_t)(rng()&INT32_MAX);if(x==0)x=1;if(!check(x))return 3;}if(quantiva_q_db_from_ratio_q16(0,&o)||o!=91||quantiva_q_db_from_ratio_q16(-1,&o)||o!=91||quantiva_q_db_from_ratio_q16(1,0))return 4;puts("systematic ratio grid + boundaries + deterministic seeded long-double 20log10 differential PASS");return 0;}

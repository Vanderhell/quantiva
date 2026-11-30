#include <stdint.h>
#include <stdio.h>
#include "../src/internal/q_arithmetic_support.h"
static uint32_t s=591;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int32_t candidate(int32_t x){int32_t y;if(x>=0)return x;if(!quantiva_internal_q_mul_round_even(x,8192,16,&y))return INT32_MAX;return y;}
static int32_t ref(int32_t x){if(x>=0)return x;uint32_t a=(uint32_t)(-(int64_t)x),q=a/8,r=a%8;if(r>4||(r==4&&(q&1u)))++q;return -(int32_t)q;}
int main(void){const int32_t e[]={INT32_MIN,INT32_MIN+1,-17,-12,-9,-8,-5,-4,-3,-1,0,1,INT32_MAX-1,INT32_MAX};int32_t x;unsigned i;for(i=0;i<14;i++)if(candidate(e[i])!=ref(e[i]))return 1;for(x=-32768;x<32768;x++)if(candidate(x)!=ref(x))return 2;for(i=0;i<1000000;i++){x=(int32_t)rng();if(candidate(x)!=ref(x))return 3;}puts("endpoint/tie matrix + exhaustive int16 + 1M full-width composition vs exact nearest-even PASS");return 0;}

#include <stdint.h>
#include <stdio.h>
#include <quantiva/q_hard_sigmoid_q16.h>
static uint32_t s=592;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int32_t from_bits(uint32_t bits){return bits<=INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));}
static int32_t ref(int32_t x){int64_t magnitude,q;uint32_t remainder;int negative;if(x<=-196608)return 0;if(x>=196608)return 65536;negative=x<0;magnitude=negative?-(int64_t)x:(int64_t)x;q=magnitude/6;remainder=(uint32_t)(magnitude%6);if(remainder>3u||(remainder==3u&&(q&1)!=0))++q;return (int32_t)(32768+(negative?-q:q));}
int main(void){const int32_t e[]={INT32_MIN,-196610,-196609,-196608,-196607,-5,-4,-3,-1,0,1,3,4,5,196607,196608,196609,INT32_MAX};int32_t x,y;unsigned i;for(i=0;i<18;i++)if(!quantiva_q_hard_sigmoid_q16(e[i],&y)||y!=ref(e[i]))return 1;for(x=-32768;x<32768;x++)if(!quantiva_q_hard_sigmoid_q16(x,&y)||y!=ref(x))return 2;for(i=0;i<1000000;i++){x=from_bits(rng());if(!quantiva_q_hard_sigmoid_q16(x,&y)||y!=ref(x))return 3;}if(quantiva_q_hard_sigmoid_q16(0,0))return 4;puts("threshold matrix + exhaustive int16 + 1M seeded full-width composition/oracle PASS");return 0;}

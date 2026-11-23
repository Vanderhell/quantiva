#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include "pc_unit_map.h"
static uint32_t s=0x123f9a65u;static uint32_t next(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static uint32_t ref(int32_t x,int32_t lo,int32_t hi){if(x<=lo)return 0;if(x>=hi)return 65536;uint64_t n=(uint64_t)((int64_t)x-lo)*65536u,d=(uint64_t)((int64_t)hi-lo),q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;return (uint32_t)q;}
static int check(int32_t x,int32_t lo,int32_t hi){uint32_t q=123;if(lo>=hi)return 0;return !pc_q_unit_interval_map_experiment(x,lo,hi,&q)||q!=ref(x,lo,hi)||q>65536u;}
int main(void){for(int lo=-8;lo<=8;lo++)for(int hi=lo+1;hi<=8;hi++)for(int x=-16;x<=16;x++)if(check(x,lo,hi))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(unsigned a=0;a<7;a++)for(unsigned b=0;b<7;b++)if(e[a]<e[b])for(unsigned x=0;x<7;x++)if(check(e[x],e[a],e[b]))return 2;for(unsigned k=0;k<100000;k++){int32_t lo=(int32_t)next(),hi=(int32_t)next(),x=(int32_t)next();if(lo==hi)continue;if(lo>hi){int32_t t=lo;lo=hi;hi=t;}if(check(x,lo,hi))return 3;}uint32_t out=77;if(pc_q_unit_interval_map_experiment(0,4,4,&out)||out!=77)return 4;if(pc_q_unit_interval_map_experiment(0,0,1,NULL))return 5;puts("PASS: 4488 exhaustive + 343 endpoint combinations + 100000 seeded + invalids");return 0;}

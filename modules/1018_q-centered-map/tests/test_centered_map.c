#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include "../include/centered_map.h"
static uint32_t s=0x18183a0bu;static uint32_t next(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int32_t ref(int32_t x,int32_t c,uint32_t r){int64_t d=(int64_t)x-c;if(d>=(int64_t)r)return 32768;if(d<=-(int64_t)r)return -32768;int64_t n=d*32768;int neg=n<0;uint64_t m=neg?(uint64_t)-n:(uint64_t)n,q=m/r,rem=m%r;if(rem>r-rem||(rem==r-rem&&(q&1u)))q++;return neg?-(int32_t)q:(int32_t)q;}
static int check(int32_t x,int32_t c,uint32_t r){int32_t o=7;if(!r)return !pc_q_centered_map_experiment(x,c,r,&o)&&o==7;return !pc_q_centered_map_experiment(x,c,r,&o)||o!=ref(x,c,r)||o< -32768||o>32768;}
int main(void){for(int x=-16;x<=16;x++)for(int c=-8;c<=8;c++)for(uint32_t r=1;r<=8;r++)if(check(x,c,r))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};const uint32_t rad[]={1,2,UINT32_C(0x7fffffff),UINT32_MAX};for(unsigned i=0;i<7;i++)for(unsigned j=0;j<7;j++)for(unsigned k=0;k<4;k++)if(check(e[i],e[j],rad[k]))return 2;for(unsigned n=0;n<100000;n++){int32_t x=(int32_t)next(),c=(int32_t)next();uint32_t r=next();if(check(x,c,r))return 3;}puts("PASS: small exhaustive + 196 boundary/radius cases + 100000 seeded");return 0;}

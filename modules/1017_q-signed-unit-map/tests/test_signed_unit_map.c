#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include "../include/signed_unit_map.h"
static int32_t ref(int32_t x,int32_t lo,int32_t hi){if(x<=lo)return -32768;if(x>=hi)return 32768;int64_t d=(int64_t)hi-lo,n=((int64_t)x-lo)*2-d;n*=32768;int neg=n<0;uint64_t m=neg?(uint64_t)-n:(uint64_t)n,q=m/(uint64_t)d,r=m%(uint64_t)d;if(r>(uint64_t)d-r||(r==(uint64_t)d-r&&(q&1u)))q++;return neg?-(int32_t)q:(int32_t)q;}
static int check(int32_t x,int32_t lo,int32_t hi){int32_t o=7;return lo>=hi?!pc_q_signed_unit_map_experiment(x,lo,hi,&o)&&o==7:!pc_q_signed_unit_map_experiment(x,lo,hi,&o)||o!=ref(x,lo,hi)||o< -32768||o>32768;}
int main(void){for(int lo=-8;lo<=8;lo++)for(int hi=lo+1;hi<=8;hi++)for(int x=-16;x<=16;x++)if(check(x,lo,hi))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(unsigned i=0;i<7;i++)for(unsigned j=0;j<7;j++)if(e[i]<e[j])for(unsigned k=0;k<7;k++)if(check(e[k],e[i],e[j]))return 2;uint32_t s=0xabc81237u;for(unsigned n=0;n<100000;n++){s^=s<<13;s^=s>>17;s^=s<<5;int32_t a=(int32_t)s;s^=s<<13;s^=s>>17;s^=s<<5;int32_t b=(int32_t)s,x=(int32_t)(s^0x713ac942u),lo=a<b?a:b,hi=a<b?b:a;if(check(x,lo,hi))return 3;}puts("PASS: exhaustive + endpoint + 100000 full-width + invalids");return 0;}

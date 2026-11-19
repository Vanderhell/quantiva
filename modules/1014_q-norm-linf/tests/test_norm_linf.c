#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <limits.h>
#include "../include/norm_linf.h"
static uint32_t s=0x5c179b23u;static uint32_t next(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static uint64_t mag(int32_t x){return x<0?(uint64_t)(-(int64_t)x):(uint64_t)x;}
static int check(const int32_t*v,size_t n){uint64_t b=0;for(size_t i=0;i<n;i++)if(mag(v[i])>b)b=mag(v[i]);uint32_t o=77;return !pc_q_norm_linf_i32_experiment(v,n,&o)||o!=b;}
int main(void){for(int a=-128;a<128;a++)for(int b=-128;b<128;b++){int32_t v[]={a,b};if(check(v,2))return 1;}const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(unsigned a=0;a<7;a++)for(unsigned b=0;b<7;b++)for(unsigned c=0;c<7;c++){int32_t v[]={e[a],e[b],e[c]};if(check(v,3))return 2;}for(unsigned t=0;t<100000;t++){size_t n=1+next()%8;int32_t v[8];for(size_t i=0;i<n;i++)v[i]=(int32_t)next();if(check(v,n))return 3;}uint32_t o=9;int32_t v[]={1};if(pc_q_norm_linf_i32_experiment(NULL,1,&o)||o!=9)return 4;if(pc_q_norm_linf_i32_experiment(v,0,&o)||o!=9)return 5;if(pc_q_norm_linf_i32_experiment(v,1,NULL))return 6;puts("PASS: 65536 exhaustive int8 pairs + 343 endpoints + 100000 seeded + invalids");return 0;}

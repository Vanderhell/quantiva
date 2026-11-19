#include "../include/pc_residual_tolerance_q.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=900123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int oracle(int32_t x,uint32_t t){int64_t w=x;uint64_t m=(uint64_t)(w<0?-w:w);return m<=t;}
int main(void){for(int x=-32768;x<=32767;x++)for(uint32_t t=0;t<=32768;t+=257)assert(pc_residual_tolerance_q(x,t)==oracle(x,t));assert(!pc_residual_tolerance_q(INT32_MIN,UINT32_C(0x7fffffff)));assert(pc_residual_tolerance_q(INT32_MIN,UINT32_C(0x80000000)));assert(pc_residual_tolerance_q(INT32_MIN,UINT32_MAX));assert(pc_residual_tolerance_q(INT32_MAX,UINT32_C(0x80000000)));for(int i=0;i<500000;i++){int32_t x=(int32_t)r();uint32_t t=r();assert(pc_residual_tolerance_q(x,t)==oracle(x,t));}puts("PASS reduced sweep +500000 seeded full-width cases and int32 boundaries");return 0;}

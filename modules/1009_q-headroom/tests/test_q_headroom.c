#include <stdint.h>
#include <limits.h>
#include <inttypes.h>
#include <stdio.h>
#include "../include/q_headroom.h"
static uint8_t oracle(int32_t x){uint8_t h=0;for(unsigned s=1;s<=31;s++){int64_t y=(int64_t)x*((int64_t)1<<s);if(y<INT32_MIN||y>INT32_MAX)break;h=(uint8_t)s;}return h;}
static int check(int32_t x){uint8_t h=pc_q_headroom_i32_experiment(x);if(h!=oracle(x))return 1;if(h<31){int64_t y=(int64_t)x*((int64_t)1<<(h+1));if(y>=INT32_MIN&&y<=INT32_MAX)return 2;}return 0;}
int main(void){for(int32_t x=-32768;x<=32767;x++)if(check(x))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-2,-1,0,1,2,INT32_MAX-1,INT32_MAX};for(unsigned i=0;i<9;i++)if(check(e[i]))return 2;uint32_t state=UINT32_C(0x1009b77);for(uint32_t i=0;i<1000000;i++){state^=state<<13;state^=state>>17;state^=state<<5;int32_t x=(int32_t)((int64_t)state-INT64_C(2147483648));if(check(x)){fprintf(stderr,"differential failure at case %" PRIu32 " x=%" PRId32 "\n",i,x);return 3;}}puts("PASS: exhaustive int16 + signed endpoints + 1M seeded full-width differential/property cases");return 0;}

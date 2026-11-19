#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include "../include/q_shift_sat.h"
static int32_t oracle(int32_t x,unsigned s){if(x==0)return 0;if(s>=31u)return x<0?INT32_MIN:INT32_MAX;int64_t y=(int64_t)x*((int64_t)1<<s);return y>INT32_MAX?INT32_MAX:y<INT32_MIN?INT32_MIN:(int32_t)y;}
int main(void){for(int32_t x=-32768;x<=32767;x++)for(unsigned s=0;s<=16;s++)if(pc_q_shift_sat_i32_experiment(x,s)!=oracle(x,s))return 1;const int32_t e[]={INT32_MIN,INT32_MIN+1,-2,-1,0,1,2,INT32_MAX-1,INT32_MAX};for(unsigned i=0;i<9;i++)for(unsigned s=0;s<=40;s++)if(pc_q_shift_sat_i32_experiment(e[i],s)!=oracle(e[i],s))return 2;if(pc_q_shift_sat_i32_experiment(0,UINT_MAX)!=0)return 3;puts("PASS: exhaustive int16 x shifts 0..16 + endpoints x shifts 0..40");return 0;}

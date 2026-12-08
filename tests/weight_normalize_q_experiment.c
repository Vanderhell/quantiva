#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/weight_normalize_q.h>
static int check(const uint32_t*w,unsigned n){uint32_t out[32];if(!quantiva_weight_normalize_q(w,n,out))return 0;uint64_t sum=0;for(unsigned i=0;i<n;i++)sum+=out[i];return sum==65536u;}
int main(void){const uint32_t a[]={1,1,1},b[]={UINT32_MAX,UINT32_MAX,1},z[]={0,0},tie[]={1,1,1,1};if(!check(a,3)||!check(b,3)||!check(tie,4))return 1;uint32_t out[]={7,8,9};if(quantiva_weight_normalize_q(z,2,out)||out[0]!=7||out[1]!=8||quantiva_weight_normalize_q(NULL,1,out)||quantiva_weight_normalize_q(a,0,out)||quantiva_weight_normalize_q(a,33,out)||quantiva_weight_normalize_q(a,3,NULL))return 2;uint32_t alias[]={1,2,3};if(!quantiva_weight_normalize_q(alias,3,alias)||alias[0]+alias[1]+alias[2]!=65536u)return 3;puts("zero/tie/max weights, exact sum, invalid preservation and alias PASS");return 0;}

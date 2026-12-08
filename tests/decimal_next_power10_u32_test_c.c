#include <quantiva/decimal_next_power10_u32.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t state=0xa341316cu;
static uint32_t rng(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int oracle(uint32_t x,uint32_t *out){uint32_t p=1u;while(p<x){if(p>UINT32_MAX/10u)return 0;p*=10u;}*out=p;return 1;}
int main(void){uint32_t x,i,want,out;for(x=0;x<=65535u;++x){int ok=oracle(x,&want);out=77u;if(quantiva_decimal_next_power10_u32(x,&out)!=ok||(ok&&out!=want)||(!ok&&out!=77u))return 1;}for(i=0;i<1000000u;++i){x=rng();int ok=oracle(x,&want);out=77u;if(quantiva_decimal_next_power10_u32(x,&out)!=ok||(ok&&out!=want)||(!ok&&out!=77u)){printf("mismatch %lu\n",(unsigned long)x);return 2;}}for(i=0;i<10u;++i){uint32_t p=1u;unsigned k;for(k=0;k<i;++k)p*=10u;if(!quantiva_decimal_next_power10_u32(p,&out)||out!=p)return 3;if(i<9u&&(!quantiva_decimal_next_power10_u32(p+1u,&out)||out!=p*10u))return 4;if(p>1u&&(!quantiva_decimal_next_power10_u32(p-1u,&out)||out!=p))return 5;}out=123u;if(quantiva_decimal_next_power10_u32(UINT32_MAX,&out)||out!=123u)return 6;if(quantiva_decimal_next_power10_u32(0u,0))return 7;puts("PASS exhaustive uint16, 1M seeded uint32, transitions and transactional failures");return 0;}

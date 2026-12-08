#include <quantiva/decimal_is_power10_u32.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t rng_state=0x6d2b79f5u;
static uint32_t rng(void){rng_state^=rng_state<<13;rng_state^=rng_state>>17;rng_state^=rng_state<<5;return rng_state;}
static int oracle(uint32_t x){static const uint32_t p[]={1u,10u,100u,1000u,10000u,100000u,1000000u,10000000u,100000000u,1000000000u};unsigned i;for(i=0;i<10u;++i)if(x==p[i])return 1;return 0;}
int main(void){uint32_t x,i;for(x=0;x<=65535u;++x)if(quantiva_decimal_is_power10_u32(x)!=oracle(x))return 1;for(i=0;i<1000000u;++i){x=rng();if(quantiva_decimal_is_power10_u32(x)!=oracle(x)){printf("mismatch %lu\n",(unsigned long)x);return 2;}}for(i=0;i<10u;++i){uint32_t p=1u;unsigned k;for(k=0;k<i;++k)p*=10u;if(!quantiva_decimal_is_power10_u32(p))return 3;if(p>1u&&quantiva_decimal_is_power10_u32(p-1u))return 4;if(quantiva_decimal_is_power10_u32(p+1u))return 5;}if(quantiva_decimal_is_power10_u32(0u)||quantiva_decimal_is_power10_u32(UINT32_MAX))return 6;puts("PASS exhaustive uint16, 1M seeded uint32, all decimal-power neighbors");return 0;}

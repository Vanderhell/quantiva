#include <stddef.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/tick8_expand_u32.h>

static uint32_t rng=UINT32_C(0x2342A55A);
static uint32_t next_u32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
/* Independent epoch enumeration around reference's 256-tick block. */
static bool oracle(uint32_t reference,uint8_t raw,uint32_t *out){
    int64_t base=(int64_t)(reference&UINT32_C(0xffffff00))+(int64_t)raw;
    int64_t found=0;unsigned matches=0;int k;
    for(k=-2;k<=2;++k){int64_t c=base+(int64_t)k*256;int64_t d=c-(int64_t)reference;
      if(c>=0&&c<=UINT32_MAX&&d>-128&&d<128){found=c;++matches;}}
    if (matches != 1u) return false;
    *out = (uint32_t)found;
    return true;
}
static void check(uint32_t ref,uint8_t raw){uint32_t got=UINT32_C(0xa55aa55a),expected=0;bool ok=oracle(ref,raw,&expected);assert(quantiva_tick8_expand_u32(ref,raw,&got)==ok);if(ok){assert(got==expected);assert((uint8_t)got==raw);assert(got-ref<128u||ref-got<128u);}else assert(got==UINT32_C(0xa55aa55a));}
int main(void){static const uint32_t refs[]={0u,1u,127u,128u,255u,256u,257u,65535u,65536u,UINT32_MAX-256u,UINT32_MAX-127u,UINT32_MAX};unsigned i;uint32_t n=0;
 for(i=0;i<sizeof refs/sizeof refs[0];++i){unsigned raw;for(raw=0;raw<256u;++raw){check(refs[i],(uint8_t)raw);++n;}}
 for(i=0;i<1000000u;++i){check(next_u32(),(uint8_t)next_u32());++n;}
 assert(!quantiva_tick8_expand_u32(0u,0u,NULL));printf("PASS: %u tick8 expansions vs independent epoch enumeration\n",(unsigned)n);return 0;}

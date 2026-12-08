#include <stddef.h>
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/tick24_expand_u32.h>
#define MASK UINT32_C(0x00ffffff)
#define HALF UINT32_C(0x00800000)
static uint32_t rng=UINT32_C(0x2343A55A);
static uint32_t next_u32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
/* Enumerate congruent uint32 epochs around reference using int64 arithmetic. */
static bool oracle(uint32_t reference,uint32_t raw,uint32_t *out){
    int64_t base=(int64_t)(reference&~MASK)+(int64_t)raw;
    int64_t found=0;unsigned matches=0;int k;
    if(raw>MASK)return false;
    for(k=-2;k<=2;++k){int64_t c=base+(int64_t)k*INT64_C(0x01000000);int64_t d=c-(int64_t)reference;
      if(c>=0&&c<=UINT32_MAX&&d>-(int64_t)HALF&&d<(int64_t)HALF){found=c;++matches;}}
    if(matches!=1u)return false;
    *out=(uint32_t)found;
    return true;
}
static void check(uint32_t ref,uint32_t raw){uint32_t got=UINT32_C(0xa55aa55a),expected=0;bool ok=oracle(ref,raw,&expected);assert(quantiva_tick24_expand_u32(ref,raw,&got)==ok);if(ok){uint32_t dist=got>=ref?got-ref:ref-got;assert(got==expected);assert((got&MASK)==raw);assert(dist<HALF);}else assert(got==UINT32_C(0xa55aa55a));}
int main(void){static const uint32_t refs[]={0u,1u,HALF-1u,HALF, MASK, MASK+1u, MASK+2u,UINT32_MAX-UINT32_C(0x00ffffff),UINT32_MAX-UINT32_C(0x007fffff),UINT32_MAX};static const uint32_t raws[]={0u,1u,HALF-1u,HALF,HALF+1u,MASK-1u,MASK,MASK+1u,UINT32_MAX};uint32_t i,j,n=0;
 for(i=0;i<=MASK;++i){check(UINT32_C(0x23456789),i);++n;}
 for(i=0;i<sizeof refs/sizeof refs[0];++i)for(j=0;j<sizeof raws/sizeof raws[0];++j){check(refs[i],raws[j]);++n;}
 for(i=0;i<1000000u;++i){check(next_u32(),next_u32());++n;}
 assert(!quantiva_tick24_expand_u32(0u,0u,NULL));printf("PASS: %u tick24 expansions vs independent epoch enumeration\n",(unsigned)n);return 0;}

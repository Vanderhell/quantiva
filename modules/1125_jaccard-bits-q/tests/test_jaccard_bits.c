#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "../include/jaccard_bits.h"
#include "../../../../include/roundmath/pc_jaccard_bits_q.h"

static uint32_t ref(uint32_t a, uint32_t b, unsigned n)
{
    uint32_t mask = n == 32u ? UINT32_MAX : ((UINT32_C(1) << n) - 1u);
    uint32_t x = (a & mask) | (b & mask), y = (a & mask) & (b & mask);
    unsigned u = 0u, i = 0u;
    while (x != 0u) { u += (unsigned)(x & 1u); x >>= 1u; }
    while (y != 0u) { i += (unsigned)(y & 1u); y >>= 1u; }
    if (u == 0u) return UINT32_C(65536);
    {
        uint32_t num = (uint32_t)i * UINT32_C(65536), q = num / u, r = num % u;
        if (r > u-r || (r == u-r && (q & 1u))) ++q;
        return q;
    }
}

static int check(uint32_t a,uint32_t b,unsigned n)
{
    uint32_t x=0u,y=0u,e=ref(a,b,n);
    return pc_jaccard_bits_q_experiment(a,b,n,&x) && pc_jaccard_bits_q(a,b,n,&y) && x==e && y==e;
}

int main(void)
{
    uint32_t out=91u, state=UINT32_C(0x1125cafe);
    for(uint32_t a=0u;a<256u;++a) for(uint32_t b=0u;b<256u;++b) assert(check(a,b,8u));
    for(unsigned n=1u;n<=32u;++n) {
        uint32_t edge[]={0u,1u,UINT32_C(0x7fffffff),UINT32_C(0x80000000),UINT32_C(0xfffffffe),UINT32_MAX};
        for(unsigned i=0u;i<6u;++i) for(unsigned j=0u;j<6u;++j) assert(check(edge[i],edge[j],n));
    }
    for(unsigned i=0u;i<100000u;++i) {
        state=state*UINT32_C(1664525)+UINT32_C(1013904223); uint32_t a=state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223); uint32_t b=state;
        assert(check(a,b,(state%32u)+1u));
    }
    assert(!pc_jaccard_bits_q_experiment(0u,0u,0u,&out) && out==91u);
    assert(!pc_jaccard_bits_q_experiment(0u,0u,33u,&out) && out==91u);
    assert(!pc_jaccard_bits_q_experiment(0u,0u,8u,NULL));
    puts("65,536 exhaustive 8-bit pairs + 1,152 boundaries + 100k seeded: PASS");
    return 0;
}

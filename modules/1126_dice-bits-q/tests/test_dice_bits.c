#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_dice_bits.h"
static unsigned pc(uint32_t x){unsigned n=0;while(x){n+=(unsigned)(x&1u);x>>=1u;}return n;}
static uint32_t ref(uint32_t a,uint32_t b,unsigned n)
{
    uint32_t m=n==32u?UINT32_MAX:((UINT32_C(1)<<n)-1u);a&=m;b&=m;
    unsigned i=pc(a&b),d=pc(a)+pc(b);if(!d)return UINT32_C(65536);
    uint32_t z=(uint32_t)i*UINT32_C(131072),q=z/d,r=z%d;
    if(r>d-r||(r==d-r&&(q&1u))) ++q;
    return q;
}
int main(void)
{
    uint32_t state=UINT32_C(0x1126beef),out=55u;
    for(uint32_t a=0;a<256u;++a)for(uint32_t b=0;b<256u;++b){uint32_t x;assert(pc_dice_bits_q_experiment(a,b,8u,&x)&&x==ref(a,b,8u));}
    for(unsigned i=0;i<100000u;++i){state=state*UINT32_C(1664525)+UINT32_C(1013904223);uint32_t a=state;state=state*UINT32_C(1664525)+UINT32_C(1013904223);uint32_t b=state;unsigned n=state%32u+1u;uint32_t x;assert(pc_dice_bits_q_experiment(a,b,n,&x)&&x==ref(a,b,n));}
    assert(!pc_dice_bits_q_experiment(0,0,0,&out)&&out==55u);
    assert(!pc_dice_bits_q_experiment(0,0,33,&out)&&out==55u);
    assert(!pc_dice_bits_q_experiment(0,0,8,NULL));
    puts("65,536 exhaustive 8-bit pairs + 100k seeded Dice reference cases: PASS");return 0;
}

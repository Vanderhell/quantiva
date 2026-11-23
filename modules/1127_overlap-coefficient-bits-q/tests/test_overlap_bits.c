#include <stddef.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_overlap_bits.h"
static unsigned pc(uint32_t x){unsigned n=0;while(x){n+=(unsigned)(x&1u);x>>=1u;}return n;}
static uint32_t ref(uint32_t a,uint32_t b,unsigned n){uint32_t m=n==32u?UINT32_MAX:((UINT32_C(1)<<n)-1u);a&=m;b&=m;unsigned x=pc(a),y=pc(b),d=x<y?x:y,i=pc(a&b);if(!d)return x==0u&&y==0u?65536u:0u;uint32_t z=i*65536u,q=z/d,r=z%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return q;}
static uint32_t jaccard(uint32_t a,uint32_t b){unsigned i=pc(a&b),u=pc(a|b);return u? (uint32_t)i*65536u/u:65536u;}
int main(void){uint32_t s=UINT32_C(0x1127cafe),out=31u;for(uint32_t a=0;a<256u;++a)for(uint32_t b=0;b<256u;++b){uint32_t x;assert(pc_overlap_coefficient_bits_q_experiment(a,b,8u,&x)&&x==ref(a,b,8u));}for(unsigned k=0;k<100000u;++k){s=s*1664525u+1013904223u;uint32_t a=s;s=s*1664525u+1013904223u;uint32_t b=s;unsigned n=s%32u+1u;uint32_t x;assert(pc_overlap_coefficient_bits_q_experiment(a,b,n,&x)&&x==ref(a,b,n));}assert(pc_overlap_coefficient_bits_q_experiment(3u,7u,3u,&out)&&out==65536u);assert(jaccard(3u,7u)<out);assert(!pc_overlap_coefficient_bits_q_experiment(0,0,0,&out)&&out==65536u);assert(!pc_overlap_coefficient_bits_q_experiment(0,0,33,&out)&&out==65536u);assert(!pc_overlap_coefficient_bits_q_experiment(0,0,8,NULL));puts("65,536 exhaustive pairs + containment distinction + 100k seeded: PASS");return 0;}

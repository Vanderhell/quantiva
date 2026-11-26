#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/frame_efficiency_q.h"

static uint32_t oracle(uint32_t payload, uint32_t total, unsigned f) {
    uint64_t n=(uint64_t)payload*((uint64_t)1u<<f), q=n/total, r=n%total;
    if (r>(uint64_t)total-r || (r==(uint64_t)total-r && (q&1u))) ++q;
    return (uint32_t)q;
}
static uint32_t state=0x6D2B79F5u;
static uint32_t next(void) { state^=state<<13; state^=state>>17; state^=state<<5; return state; }
int main(void) {
    unsigned cases=0;
    for (uint32_t total=1; total<=128; ++total) {
        uint32_t previous[17]={0};
        for (uint32_t payload=0; payload<=total; ++payload) {
            for (unsigned f=0; f<=16; ++f) {
                uint32_t q=UINT32_MAX;
                assert(quantiva_frame_efficiency_q_experiment(payload,total,f,&q));
                assert(q==oracle(payload,total,f));
                assert(q<=(UINT32_C(1)<<f));
                assert(q>=previous[f]);
                previous[f]=q;
                ++cases;
            }
        }
    }
    assert(cases==142528u);
    for (unsigned i=0; i<1000000u; ++i) {
        uint32_t total=next(); if (!total) total=1;
        uint32_t payload=next()%(total+(total==UINT32_MAX ? 0u : 1u));
        unsigned f=next()%32u; uint32_t q=0;
        assert(quantiva_frame_efficiency_q_experiment(payload,total,f,&q));
        assert(q==oracle(payload,total,f));
        assert(q<=(UINT32_C(1)<<f));
    }
    { uint32_t q=0; assert(quantiva_frame_efficiency_q_experiment(UINT32_MAX,UINT32_MAX,31,&q)&&q==UINT32_C(0x80000000));
      assert(quantiva_frame_efficiency_q_experiment(16,20,16,&q)&&q==52429u);
      assert(quantiva_frame_efficiency_q_experiment(1,8,2,&q)&&q==0u);
      assert(quantiva_frame_efficiency_q_experiment(3,8,2,&q)&&q==2u);
      assert(quantiva_frame_efficiency_q_experiment(0,UINT32_MAX,31,&q)&&q==0u); }
    { uint32_t q=77; assert(!quantiva_frame_efficiency_q_experiment(1,0,16,&q)&&q==77);
      assert(!quantiva_frame_efficiency_q_experiment(2,1,16,&q)&&q==77);
      assert(!quantiva_frame_efficiency_q_experiment(1,1,32,&q)&&q==77);
      assert(!quantiva_frame_efficiency_q_experiment(1,1,16,NULL)); }
    return 0;
}

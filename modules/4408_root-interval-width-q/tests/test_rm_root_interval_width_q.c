#include <stddef.h>
#include "../include/pc_root_interval_width_q.h"
#include <assert.h>
#include <limits.h>

int main(void)
{
    uint32_t w=123;
    for(int lo=-128;lo<=127;++lo) for(int hi=lo;hi<=127;++hi) {
        assert(pc_root_interval_width_q(lo,hi,&w));
        assert(w==(uint32_t)(hi-lo));
    }
    assert(pc_root_interval_width_q(INT32_MIN,INT32_MIN,&w) && w==0u);
    assert(pc_root_interval_width_q(INT32_MIN,INT32_MAX,&w) && w==UINT32_MAX);
    assert(pc_root_interval_width_q(-1,0,&w) && w==1u);
    assert(pc_root_interval_width_q(0,INT32_MAX,&w) && w==(uint32_t)INT32_MAX);
    w=77;
    assert(!pc_root_interval_width_q(1,0,&w) && w==77u);
    assert(!pc_root_interval_width_q(0,1,NULL));
    return 0;
}

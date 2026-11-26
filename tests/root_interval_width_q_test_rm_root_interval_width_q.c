#include "quantiva/root_interval_width_q.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
    uint32_t w=123;
    for(int lo=-128;lo<=127;++lo) for(int hi=lo;hi<=127;++hi) {
        assert(quantiva_root_interval_width_q(lo,hi,&w));
        assert(w==(uint32_t)(hi-lo));
    }
    assert(quantiva_root_interval_width_q(INT32_MIN,INT32_MIN,&w) && w==0u);
    assert(quantiva_root_interval_width_q(INT32_MIN,INT32_MAX,&w) && w==UINT32_MAX);
    assert(quantiva_root_interval_width_q(-1,0,&w) && w==1u);
    assert(quantiva_root_interval_width_q(0,INT32_MAX,&w) && w==(uint32_t)INT32_MAX);
    w=77;
    assert(!quantiva_root_interval_width_q(1,0,&w) && w==77u);
    assert(!quantiva_root_interval_width_q(0,1,NULL));
    return 0;
}

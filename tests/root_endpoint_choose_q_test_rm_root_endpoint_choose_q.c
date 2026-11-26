#include "quantiva/root_endpoint_choose_q.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>

static void invalid(int32_t lo,int32_t hi,int32_t fl,int32_t fh)
{
    int32_t out=12345;
    assert(!quantiva_root_endpoint_choose_q(lo,hi,fl,fh,&out));
    assert(out==12345);
}
int main(void)
{
    int32_t x;
    for(int lo=-8;lo<=8;++lo) for(int hi=lo+1;hi<=8;++hi)
      for(int fl=-8;fl<=8;++fl) for(int fh=-8;fh<=8;++fh) {
        int valid=fl==0 || fh==0 || ((fl<0)!=(fh<0));
        if(valid) {
            int expected=(fl<0?-fl:fl) <= (fh<0?-fh:fh) ? lo : hi;
            assert(quantiva_root_endpoint_choose_q(lo,hi,fl,fh,&x));
            assert(x==expected);
        } else invalid(lo,hi,fl,fh);
      }
    assert(quantiva_root_endpoint_choose_q(INT32_MIN,INT32_MAX,INT32_MIN,INT32_MAX,&x));
    assert(x==INT32_MAX);
    assert(quantiva_root_endpoint_choose_q(-10,10,0,0,&x) && x==-10);
    invalid(0,1,1,2);
    invalid(1,1,-1,1);
    assert(!quantiva_root_endpoint_choose_q(0,1,-1,1,NULL));
    return 0;
}

#include "quantiva/root_shaper_q.h"
#include <stddef.h>

bool quantiva_root_shaper_q16_experiment(uint32_t input_q16, uint32_t *out_q16)
{
    const uint64_t scale=UINT64_C(65536);
    uint64_t n,lo=0u,hi=scale+1u,root,remainder;
    if(out_q16==NULL || input_q16>UINT32_C(65536))return false;
    n=(uint64_t)input_q16*scale;
    while(lo+1u<hi){
        uint64_t mid=lo+(hi-lo)/2u;
        if(mid*mid<=n)lo=mid;else hi=mid;
    }
    root=lo;
    remainder=n-root*root;
    if(4u*remainder>4u*root+1u)++root;
    *out_q16=(uint32_t)root;
    return true;
}

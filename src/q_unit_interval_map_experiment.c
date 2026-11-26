#include "quantiva/unit_map.h"
#include <stddef.h>
bool quantiva_q_unit_interval_map_experiment(int32_t x,int32_t lo,int32_t hi,uint32_t*out){if(!out||lo>=hi)return false;if(x<=lo){*out=0;return true;}if(x>=hi){*out=65536u;return true;}uint64_t n=(uint64_t)((int64_t)x-lo)*65536u,d=(uint64_t)((int64_t)hi-lo),q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))q++;*out=(uint32_t)q;return true;}

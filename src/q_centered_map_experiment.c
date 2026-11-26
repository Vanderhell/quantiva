#include "quantiva/centered_map.h"
#include <stddef.h>
#include <stdint.h>
bool quantiva_q_centered_map_experiment(int32_t x,int32_t center,uint32_t radius,int32_t*out){if(!out||radius==0u)return false;int64_t delta=(int64_t)x-center;if(delta>=(int64_t)radius){*out=32768;return true;}if(delta<=-(int64_t)radius){*out=-32768;return true;}int64_t n=delta*32768;bool neg=n<0;uint64_t m=neg?(uint64_t)-n:(uint64_t)n,d=radius,q=m/d,r=m%d;if(r>d-r||(r==d-r&&(q&1u)))q++;*out=neg?-(int32_t)q:(int32_t)q;return true;}

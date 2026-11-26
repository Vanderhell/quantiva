#include "quantiva/signed_unit_map.h"
#include <stddef.h>
#include <stdint.h>
bool quantiva_q_signed_unit_map_experiment(int32_t x,int32_t lo,int32_t hi,int32_t*out){if(!out||lo>=hi)return false;if(x<=lo){*out=-32768;return true;}if(x>=hi){*out=32768;return true;}int64_t d=(int64_t)hi-lo,n=((int64_t)x-lo)*2-d;n*=32768;bool neg=n<0;uint64_t m=neg?(uint64_t)-n:(uint64_t)n,den=(uint64_t)d,q=m/den,r=m%den;if(r>den-r||(r==den-r&&(q&1u)))q++;*out=neg?-(int32_t)q:(int32_t)q;return true;}

#include "quantiva/norm_linf.h"
bool quantiva_q_norm_linf_i32_experiment(const int32_t*v,size_t n,uint32_t*out){if(!v||!out||n==0)return false;uint32_t best=0;for(size_t i=0;i<n;i++){uint32_t x=(uint32_t)v[i],m=v[i]<0?0u-x:x;if(m>best)best=m;}*out=best;return true;}

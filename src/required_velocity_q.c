#include "quantiva/required_velocity_q.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
static uint64_t isqrt64(uint64_t n) { uint64_t lo=0,hi=UINT64_C(4294967296); while(lo+1<hi){uint64_t m=lo+(hi-lo)/2; if(m<=n/m)lo=m;else hi=m;} return lo; }
bool quantiva_required_velocity_q(int32_t v,int32_t a,int32_t dx,int32_t *out) {
 int64_t ad=(int64_t)a*dx, twice, rad; uint64_t n,r,rem;
 if(!out)return false;
 if(ad>INT64_MAX/2 || ad<INT64_MIN/2)return false;
 twice=ad*2;
 if(twice>0 && (uint64_t)twice> (uint64_t)INT64_MAX-(uint64_t)((int64_t)v*v))return false;
 rad=(int64_t)v*v+twice;
 if(rad<0)return false;
 n=(uint64_t)rad; r=isqrt64(n); rem=n-r*r; if(rem>r)++r;
 if(r>INT32_MAX)return false;
 *out=(int32_t)r; return true;
}

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "quantiva/q_lorentzian_q16.h"
#define INV_PI_Q30 UINT64_C(341782638)
static uint64_t div_even(uint64_t n,uint64_t d){uint64_t q=n/d,r=n%d;if(r>d-r||(r==d-r&&(q&1u)))++q;return q;}
bool quantiva_q_lorentzian_q16(int32_t z,int32_t*out){uint64_t a,dq16,num,value;if(!out||z < -262144||z>262144)return false;a=z<0?(uint64_t)(-(int64_t)z):(uint64_t)z;dq16=65536u+div_even(a*a,65536u);num=4u*INV_PI_Q30;value=div_even(num,dq16);if(value>INT32_MAX)return false;*out=(int32_t)value;return true;}

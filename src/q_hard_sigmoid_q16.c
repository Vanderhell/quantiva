#include <stdbool.h>
#include <stdint.h>
#include "quantiva/q_hard_sigmoid_q16.h"
#include "internal/q_arithmetic_support.h"
bool quantiva_q_hard_sigmoid_q16(int32_t x,int32_t*out){int32_t sixth;if(!out)return false;if(x<=-196608){*out=0;return true;}if(x>=196608){*out=65536;return true;}if(!quantiva_internal_q_div_round_even(x,6,0,&sixth))return false;*out=sixth+32768;return true;}

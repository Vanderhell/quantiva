#include <stdbool.h>
#include <stdint.h>
#include "pc_q_hard_sigmoid_q16.h"
#include "roundmath/q_div_round_even.h"
bool pc_q_hard_sigmoid_q16(int32_t x,int32_t*out){int32_t sixth;if(!out)return false;if(x<=-196608){*out=0;return true;}if(x>=196608){*out=65536;return true;}if(!pc_q_div_round_even(x,6,0,&sixth))return false;*out=sixth+32768;return true;}

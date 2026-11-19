#include <stdbool.h>
#include <stdint.h>
bool pc_q_div_round_even(int32_t,int32_t,unsigned,int32_t*);
bool pc_q_hard_sigmoid_expression(int32_t x,int32_t*out){int32_t q;if(!out)return false;if(x<=-196608){*out=0;return true;}if(x>=196608){*out=65536;return true;}if(!pc_q_div_round_even(x,6,0,&q))return false;*out=q+32768;return true;}

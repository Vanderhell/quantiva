#include "quantiva/q_headroom.h"
#include <limits.h>
uint8_t quantiva_q_headroom_i32_experiment(int32_t x){uint32_t m=x<0?(uint32_t)(-(int64_t)x):(uint32_t)x;uint32_t limit=x<0?UINT32_C(0x80000000):(uint32_t)INT32_MAX;uint8_t h=0;while(h<31u&&m<=(limit>>(h+1u)))h++;return h;}

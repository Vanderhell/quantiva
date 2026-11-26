#include "quantiva/trajectory_trapezoid_step_q.h"
#include <stdint.h>
#define C(x) do{if(!(x))return __LINE__;}while(0)
int main(void){int32_t o=77;C(quantiva_trajectory_trapezoid_step_q(0,1000000,1000000,1,&o)&&o==1);o=77;C(!quantiva_trajectory_trapezoid_step_q(0,1,1,65536,&o)&&o==77);C(!quantiva_trajectory_trapezoid_step_q(0,1,1,0,0));C(!quantiva_trajectory_trapezoid_step_q(INT32_MAX,INT32_MAX,INT32_MAX,65535,&o)&&o==77);return 0;}

#include <stdint.h>
#include <stdio.h>
#include "quantiva/trajectory_trapezoid_step_q.h"
int main(void){int32_t p,a,b,e,o;uint32_t dt;while(scanf("%d%d%d%u%d",&p,&a,&b,&dt,&e)==5){o=0;if(!quantiva_trajectory_trapezoid_step_q(p,a,b,dt,&o)||o!=e){fprintf(stderr,"mismatch p=%d a=%d b=%d dt=%u expected=%d actual=%d\n",p,a,b,dt,e,o);return 1;}}return 0;}

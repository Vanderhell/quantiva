#include <quantiva/required_accel_q.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t vi,vf,dx;while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32,&vi,&vf,&dx)==3){int32_t out=123456;int ok=quantiva_required_accel_q(vi,vf,dx,&out);printf("%d %" PRId32 "\n",ok,out);}return 0;}

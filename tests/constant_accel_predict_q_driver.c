#include <quantiva/constant_accel_predict_q.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t p,v,a;uint32_t dt;while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %" SCNu32,&p,&v,&a,&dt)==4){int32_t out=123456;int ok=quantiva_constant_accel_predict_q(p,v,a,dt,&out);printf("%d %" PRId32 "\n",ok,out);}return 0;}

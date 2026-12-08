#include <quantiva/constant_accel_predict_q.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
int main(void){int32_t out=77;if(quantiva_constant_accel_predict_q(0,0,0,0,NULL)||out!=77)return 1;if(quantiva_constant_accel_predict_q(0,0,0,65536,&out)||out!=77)return 2;if(quantiva_constant_accel_predict_q(INT32_MAX,65536,0,1000000,&out)||out!=77)return 3;if(quantiva_constant_accel_predict_q(0,0,0,1,NULL))return 4;return 0;}

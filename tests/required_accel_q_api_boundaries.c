#include <quantiva/required_accel_q.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
int main(void){int32_t out=77;if(quantiva_required_accel_q(0,1,0,&out)||out!=77)return 1;if(quantiva_required_accel_q(0,INT32_MAX,1,&out)||out!=77)return 2;if(quantiva_required_accel_q(0,1,1,NULL))return 3;if(!quantiva_required_accel_q(0,65536,65536,&out)||out!=32768)return 4;if(!quantiva_required_accel_q(65536,0,65536,&out)||out!=-32768)return 5;return 0;}

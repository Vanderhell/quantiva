#include "quantiva/scalar_kalman_gain_q.h"
#include <assert.h>
#include <stdint.h>
int main(void){
 int32_t gain=77;
 assert(!quantiva_scalar_kalman_gain_q(0,0,&gain)&&gain==77);
 assert(quantiva_scalar_kalman_gain_q(0,1,&gain)&&gain==0);
 assert(quantiva_scalar_kalman_gain_q(1,0,&gain)&&gain==65536);
 assert(quantiva_scalar_kalman_gain_q(INT32_MAX,INT32_MAX,&gain)&&gain==32768);
 gain=77; assert(!quantiva_scalar_kalman_gain_q(-1,1,&gain)&&gain==77);
 assert(!quantiva_scalar_kalman_gain_q(1,-1,&gain)&&gain==77);
 assert(!quantiva_scalar_kalman_gain_q(1,1,0));
 return 0;
}

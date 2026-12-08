#include <quantiva/scalar_update_q.h>
#include <assert.h>
#include <stdint.h>
int main(void){
 int32_t out=7;
 assert(quantiva_scalar_update_q(INT32_MIN,INT32_MAX,0,&out)&&out==INT32_MIN);
 assert(quantiva_scalar_update_q(INT32_MIN,INT32_MAX,65536,&out)&&out==INT32_MAX);
 assert(quantiva_scalar_update_q(INT32_MIN,INT32_MAX,32768,&out)&&out==0);
 assert(quantiva_scalar_update_q(0,1,32768,&out)&&out==0);
 assert(quantiva_scalar_update_q(0,3,32768,&out)&&out==2);
 assert(quantiva_scalar_update_q(0,-3,32768,&out)&&out==-2);
 out=77; assert(!quantiva_scalar_update_q(0,1,-1,&out)&&out==77);
 assert(!quantiva_scalar_update_q(0,1,65537,&out)&&out==77);
 assert(!quantiva_scalar_update_q(0,1,0,0));
 return 0;
}

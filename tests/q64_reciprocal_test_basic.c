#include <stdint.h>
#include <limits.h>
#include "quantiva/q64_reciprocal.h"
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void){int64_t out=123;
 CHECK(quantiva_q64_reciprocal(1,0,&out)&&out==1);
 CHECK(quantiva_q64_reciprocal(1,1,&out)&&out==4);
 CHECK(quantiva_q64_reciprocal(2,1,&out)&&out==2);
 CHECK(quantiva_q64_reciprocal(8,1,&out)&&out==0);
 CHECK(quantiva_q64_reciprocal(-8,1,&out)&&out==0);
 CHECK(quantiva_q64_reciprocal(INT64_MIN,63,&out)&&out==INT64_MIN);
 CHECK(quantiva_q64_reciprocal(1,31,&out)&&out==(INT64_C(1)<<62));
 out=77; CHECK(!quantiva_q64_reciprocal(1,32,&out)&&out==77);
 CHECK(!quantiva_q64_reciprocal(0,0,&out)&&out==77);
 CHECK(!quantiva_q64_reciprocal(1,64,&out)&&out==77);
 CHECK(!quantiva_q64_reciprocal(1,UINT_MAX,&out)&&out==77);
 CHECK(!quantiva_q64_reciprocal(1,0,0));
 return 0;}

#include <stdint.h>
#include <limits.h>
#include "../include/pc_q64_sqrt.h"
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void){int64_t out=123;
 CHECK(pc_q64_sqrt(0,0,&out)&&out==0);
 CHECK(pc_q64_sqrt(1,0,&out)&&out==1);
 CHECK(pc_q64_sqrt(2,0,&out)&&out==1);
 CHECK(pc_q64_sqrt(4,0,&out)&&out==2);
 CHECK(pc_q64_sqrt(INT64_C(4294967296),32,&out)&&out==INT64_C(4294967296));
 CHECK(pc_q64_sqrt(INT64_MAX,63,&out)&&out==INT64_MAX);
 out=77; CHECK(!pc_q64_sqrt(-1,0,&out)&&out==77);
 CHECK(!pc_q64_sqrt(0,64,&out)&&out==77);
 CHECK(!pc_q64_sqrt(1,UINT_MAX,&out)&&out==77);
 CHECK(!pc_q64_sqrt(0,0,0));
 out=9; CHECK(!pc_q64_sqrt(0,0,0)&&out==9);
 return 0;}

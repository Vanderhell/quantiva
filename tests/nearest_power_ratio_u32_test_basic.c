#include "quantiva/nearest_power_ratio_u32.h"
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void){int8_t e=99;
 CHECK(quantiva_nearest_power_ratio_u32(1u,1u,&e)&&e==0);
 CHECK(quantiva_nearest_power_ratio_u32(1u,2u,&e)&&e==-1);
 CHECK(quantiva_nearest_power_ratio_u32(2u,1u,&e)&&e==1);
 CHECK(quantiva_nearest_power_ratio_u32(1u,UINT32_MAX,&e)&&e==-32);
 CHECK(quantiva_nearest_power_ratio_u32(UINT32_MAX,1u,&e)&&e==32);
 e=99;CHECK(!quantiva_nearest_power_ratio_u32(0u,1u,&e)&&e==99);
 CHECK(!quantiva_nearest_power_ratio_u32(1u,0u,&e)&&e==99);
 CHECK(!quantiva_nearest_power_ratio_u32(1u,1u,0)&&e==99);
 return 0;}

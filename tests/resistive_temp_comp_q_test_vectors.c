#include <quantiva/resistive_temp_comp_q.h>
#include <stdint.h>
int main(void)
{
 uint32_t out=77u;
 if(!quantiva_resistive_temp_comp_q(10983u,2500,3930,&out)||out!=10000u)return 1;
 if(!quantiva_resistive_temp_comp_q(1u,10000,10000,&out)||out!=0u)return 2;
 if(!quantiva_resistive_temp_comp_q(3u,10000,10000,&out)||out!=2u)return 3;
 out=77u;
 if(quantiva_resistive_temp_comp_q(1u,1,-100000000,&out)||out!=77u)return 4;
 return 0;
}

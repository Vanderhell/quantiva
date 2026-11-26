#include <stdint.h>
#include <stdbool.h>
bool quantiva_cap_proximity_score_q(int32_t,int32_t,int32_t,uint32_t*);
int main(void){uint32_t x=7u;if(!quantiva_cap_proximity_score_q(INT32_MIN,INT32_MIN,INT32_MAX,&x)||x!=0u)return 1;if(!quantiva_cap_proximity_score_q(INT32_MAX,INT32_MIN,INT32_MAX,&x)||x!=65536u)return 2;x=11u;if(quantiva_cap_proximity_score_q(0,1,1,&x)||x!=11u)return 3;return 0;}
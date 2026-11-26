#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
bool quantiva_cap_from_charge_time_q(uint32_t,uint32_t,uint32_t,uint64_t*);
int main(void){uint64_t x=9u;assert(quantiva_cap_from_charge_time_q(UINT32_MAX,UINT32_MAX,1u,&x));assert(x==UINT64_C(0xfffffffe00000001));x=7u;assert(!quantiva_cap_from_charge_time_q(1u,1u,0u,&x));assert(x==7u);assert(!quantiva_cap_from_charge_time_q(1u,1u,1u,0));return 0;}
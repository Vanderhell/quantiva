#include <assert.h>
#include <stdint.h>
#include "quantiva/quota_remaining_u32.h"
int main(void){uint32_t r=77;
 assert(quantiva_quota_remaining_u32(100,30,&r)&&r==70);
 assert(quantiva_quota_remaining_u32(100,100,&r)&&r==0);
 assert(quantiva_quota_remaining_u32(100,101,&r)&&r==0);
 assert(quantiva_quota_remaining_u32(0,UINT32_MAX,&r)&&r==0);
 assert(quantiva_quota_remaining_u32(UINT32_MAX,0,&r)&&r==UINT32_MAX);
 assert(!quantiva_quota_remaining_u32(1,0,0));return 0;}

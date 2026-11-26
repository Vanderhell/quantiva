#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include "quantiva/frame_efficiency_q.h"
static uint32_t state=0xC001D00Du;
static uint32_t next(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static void emit(uint32_t p,uint32_t t,unsigned f){uint32_t q=0;if(!quantiva_frame_efficiency_q_experiment(p,t,f,&q))return;printf("%" PRIu32 " %" PRIu32 " %u %" PRIu32 "\n",p,t,f,q);}
int main(void){for(uint32_t t=1;t<=128;++t)for(uint32_t p=0;p<=t;++p)for(unsigned f=0;f<=16;++f)emit(p,t,f);emit(UINT32_MAX,UINT32_MAX,31);emit(UINT32_MAX-1,UINT32_MAX,31);emit(0,UINT32_MAX,31);emit(1,UINT32_MAX,31);for(unsigned i=0;i<10000u;++i){uint32_t t=next();if(!t)t=1;uint32_t p=next()%(t+(t==UINT32_MAX?0u:1u));emit(p,t,next()%32u);}return 0;}

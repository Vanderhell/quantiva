#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_root_shaper_q.h"
int main(void){const uint32_t S=65536u;uint32_t previous=0u,y;unsigned long long n=0;
for(uint32_t x=0u;x<=S;++x){if(!pc_root_shaper_q16_experiment(x,&y)||y>S||y<previous)return 1;previous=y;++n;}
if(!pc_root_shaper_q16_experiment(0u,&y)||y!=0u)return 2;
if(!pc_root_shaper_q16_experiment(S/4u,&y)||y!=S/2u)return 3;
if(!pc_root_shaper_q16_experiment(S,&y)||y!=S)return 4;
y=77u;if(pc_root_shaper_q16_experiment(S+1u,&y)||y!=77u)return 5;
if(pc_root_shaper_q16_experiment(1u,NULL))return 6;
printf("PASS %llu exhaustive Q16 inputs; monotonicity, bounds, exact landmarks, invalids\n",n);return 0;}

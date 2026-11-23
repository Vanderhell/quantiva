#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_s_curve_map_q.h"

int main(void)
{
    const uint32_t scale=UINT32_C(65536);
    uint32_t previous=0u, y;
    unsigned long long n=0;
    for(uint32_t x=0u;x<=scale;++x){
        if(!pc_s_curve_map_q16_experiment(x,&y)||y>scale||y<previous)return 1;
        if(!pc_s_curve_map_q16_experiment(scale-x,&previous)||y!=scale-previous)return 2;
        previous=y;++n;
    }
    if(!pc_s_curve_map_q16_experiment(0u,&y)||y!=0u)return 3;
    if(!pc_s_curve_map_q16_experiment(scale/2u,&y)||y!=scale/2u)return 4;
    if(!pc_s_curve_map_q16_experiment(scale,&y)||y!=scale)return 5;
    y=77u;if(pc_s_curve_map_q16_experiment(scale+1u,&y)||y!=77u)return 6;
    if(pc_s_curve_map_q16_experiment(1u,NULL))return 7;
    printf("PASS %llu exhaustive Q16 inputs; monotonicity, reflection, bounds, endpoints, invalids\n",n);
    return 0;
}

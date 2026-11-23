#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "../include/pc_poisson_pmf_small_q.h"
int main(void){for(uint32_t l=0;l<=65536u;l+=256u)for(uint32_t k=0;k<=16u;k++){uint32_t x;if(!pc_poisson_pmf_small_q(l,k,&x)||x>65536u)return 1;}for(uint32_t k=0;k<=16u;k++){uint32_t x;if(!pc_poisson_pmf_small_q(0,k,&x)||x!=(k==0u?65536u:0u))return 2;}uint32_t o=77;if(pc_poisson_pmf_small_q(65537,0,&o)||o!=77||pc_poisson_pmf_small_q(1,17,&o)||o!=77||pc_poisson_pmf_small_q(0,0,NULL))return 3;puts("coarse lambda/k grid, lambda zero, range/invalid preservation PASS");return 0;}
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_geometric_cdf_q.h"
#ifdef PC_EMBEDDED_TEST
#define PC_PROB_STEP 4096u
#define PC_EXP_STEP 8u
#else
#define PC_PROB_STEP 128u
#define PC_EXP_STEP 1u
#endif
int main(void){for(uint32_t p=0;p<=65536u;p+=PC_PROB_STEP)for(uint32_t k=0;k<=128u;k+=PC_EXP_STEP){uint32_t x;if(!pc_geometric_cdf_q(p,k,&x)||x>65536u)return 1;if(k>0u){uint32_t prev;if(!pc_geometric_cdf_q(p,k-1u,&prev)||x<prev)return 2;}}uint32_t x;if(!pc_geometric_cdf_q(0,UINT32_MAX,&x)||x!=0u||!pc_geometric_cdf_q(65536,UINT32_MAX,&x)||x!=65536u||!pc_geometric_cdf_q(1,UINT32_MAX,&x)||x!=65536u)return 3;uint32_t o=77;if(pc_geometric_cdf_q(65537,0,&o)||o!=77||pc_geometric_cdf_q(0,0,NULL))return 4;puts("coarse grid monotonic/range, UINT32_MAX exponent, endpoints and invalid preservation PASS");return 0;}
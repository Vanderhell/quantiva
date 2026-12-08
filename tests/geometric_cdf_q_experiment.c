#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/geometric_cdf_q.h>
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_PROB_STEP 4096u
#define QUANTIVA_EXP_STEP 8u
#else
#define QUANTIVA_PROB_STEP 128u
#define QUANTIVA_EXP_STEP 1u
#endif
int main(void){for(uint32_t p=0;p<=65536u;p+=QUANTIVA_PROB_STEP)for(uint32_t k=0;k<=128u;k+=QUANTIVA_EXP_STEP){uint32_t x;if(!quantiva_geometric_cdf_q(p,k,&x)||x>65536u)return 1;if(k>0u){uint32_t prev;if(!quantiva_geometric_cdf_q(p,k-1u,&prev)||x<prev)return 2;}}uint32_t x;if(!quantiva_geometric_cdf_q(0,UINT32_MAX,&x)||x!=0u||!quantiva_geometric_cdf_q(65536,UINT32_MAX,&x)||x!=65536u||!quantiva_geometric_cdf_q(1,UINT32_MAX,&x)||x!=65536u)return 3;uint32_t o=77;if(quantiva_geometric_cdf_q(65537,0,&o)||o!=77||quantiva_geometric_cdf_q(0,0,NULL))return 4;puts("coarse grid monotonic/range, UINT32_MAX exponent, endpoints and invalid preservation PASS");return 0;}

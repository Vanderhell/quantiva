#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/geometric_pmf_q.h>
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_PROB_STEP 4096u
#define QUANTIVA_EXP_STEP 8u
#else
#define QUANTIVA_PROB_STEP 128u
#define QUANTIVA_EXP_STEP 1u
#endif
int main(void){for(uint32_t p=0;p<=65536u;p+=QUANTIVA_PROB_STEP)for(uint32_t k=0;k<=128u;k+=QUANTIVA_EXP_STEP){uint32_t x;if(!quantiva_geometric_pmf_q(p,k,&x)||x>p)return 1;if(k==0u&&x!=p)return 2;}uint32_t o=77;if(quantiva_geometric_pmf_q(65537,0,&o)||o!=77||quantiva_geometric_pmf_q(0,0,NULL))return 3;if(!quantiva_geometric_pmf_q(65536,UINT32_MAX,&o)||o!=0u)return 4;puts("Q grid/exponents 0..128, mass bounds, k=0/endpoint and invalid preservation PASS");return 0;}

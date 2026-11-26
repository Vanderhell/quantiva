#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "quantiva/q_inv_sigmoid_q0_16.h"
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_INV_SIGMOID_STEP 1024u
#define QUANTIVA_INV_SIGMOID_RANDOM_CASES 100u
#else
#define QUANTIVA_INV_SIGMOID_STEP 1u
#define QUANTIVA_INV_SIGMOID_RANDOM_CASES 1000000u
#endif
static uint32_t s=594;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
static int check(uint16_t p){int32_t y=99;long double v=logl((long double)p/(65536.0L-p))*65536.0L;int64_t ref=even(v);if(!quantiva_q_inv_sigmoid_q0_16(p,&y)||llabs((long long)y-ref)>1)return 0;if(p<32768u){int32_t q;if(!quantiva_q_inv_sigmoid_q0_16((uint16_t)(65536u-p),&q)||y!=-q)return 0;}return 1;}
int main(void){uint32_t p,i;int32_t o=77;for(p=1;p<=65535;p+=QUANTIVA_INV_SIGMOID_STEP)if(!check((uint16_t)p))return 1;if(!check(65535u))return 1;for(i=0;i<QUANTIVA_INV_SIGMOID_RANDOM_CASES;i++)if(!check((uint16_t)(rng()%65535u+1u)))return 2;if(quantiva_q_inv_sigmoid_q0_16(0,&o)||o!=77||quantiva_q_inv_sigmoid_q0_16(1,0))return 3;puts("systematic probability-code grid + deterministic long-double logit differential, symmetry and invalid atomicity PASS");return 0;}

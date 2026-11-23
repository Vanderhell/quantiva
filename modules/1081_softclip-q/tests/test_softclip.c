#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include "pc_softclip_q.h"
int main(void){int32_t y,prev;unsigned long long n=0;for(unsigned f=1;f<=15;f++){if(!pc_softclip_q_experiment(-32768,f,&prev))return 1;for(int32_t x=-32767;x<=32767;x++){if(!pc_softclip_q_experiment(x,f,&y)||y<prev||y<-(int32_t)(1u<<f)||y>(int32_t)(1u<<f))return 2;prev=y;n++;}for(int32_t x=1;x<=32767;x++){int32_t a,b;if(!pc_softclip_q_experiment(x,f,&a)||!pc_softclip_q_experiment(-x,f,&b)||a!=-b)return 3;}}const int32_t e[]={INT32_MIN,INT32_MIN+1,-1,0,1,INT32_MAX-1,INT32_MAX};for(unsigned f=1;f<=30;f++)for(unsigned i=0;i<7;i++){if(!pc_softclip_q_experiment(e[i],f,&y)||y<-(int32_t)(1u<<f)||y>(int32_t)(1u<<f))return 4;n++;}int32_t untouched=77;if(pc_softclip_q_experiment(1,0,&untouched)||untouched!=77)return 5;if(pc_softclip_q_experiment(1,31,&untouched)||untouched!=77)return 6;if(pc_softclip_q_experiment(1,1,NULL))return 7;printf("PASS %llu exhaustive monotonic/symmetry/bounds plus endpoints/invalids\n",n);return 0;}

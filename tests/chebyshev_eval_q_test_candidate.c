#include "quantiva/chebyshev_eval_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=887123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t*c,size_t n,int32_t xq){long double x=(long double)xq/32768.0L,t0=1,t1=x,sum=c[0];if(n>1)sum+=(long double)c[1]*t1;for(size_t k=2;k<n;k++){long double tk=2*x*t1-t0;sum+=(long double)c[k]*tk;t0=t1;t1=tk;}int64_t q=re(sum);int32_t o;assert(quantiva_chebyshev_eval_q(c,n,xq,&o));assert(llabs((long long)o-q)<=(long long)(n+1));}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_EMBED_RANDOM_CASES 1000
#define QUANTIVA_CHEB_MAX_N 8
#else
#define QUANTIVA_EMBED_RANDOM_CASES 500000
#define QUANTIVA_CHEB_MAX_N 16
#endif
int main(void){int16_t c[16]={0};int32_t o=5;assert(!quantiva_chebyshev_eval_q(c,0,0,&o)&&o==5);for(size_t n=1;n<=QUANTIVA_CHEB_MAX_N/2;n++)for(int z=0;z<QUANTIVA_EMBED_RANDOM_CASES/30;z++){for(size_t i=0;i<n;i++)c[i]=(int16_t)((int)(r()%257)-128);ck(c,n,(int32_t)(r()%65537)-32768);}for(int i=0;i<QUANTIVA_EMBED_RANDOM_CASES;i++){size_t n=1+r()%QUANTIVA_CHEB_MAX_N;for(size_t j=0;j<n;j++)c[j]=(int16_t)r();ck(c,n,(int32_t)(r()%65537)-32768);}ck(c,1,32768);puts("PASS systematic cases with deterministic full-width samples");return 0;}

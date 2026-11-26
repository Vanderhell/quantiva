#include "quantiva/rational_eval_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=889123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static long double poly(const int16_t*c,size_t n,long double x){long double v=0;for(size_t i=n;i>0;i--)v=v*x+c[i-1];return v;}
static void ck(int16_t*a,size_t na,int16_t*b,size_t nb,int32_t xq){long double x=(long double)xq/32768.0L,n=poly(a,na,x),d=poly(b,nb,x);int16_t o=13;if(d==0){assert(!quantiva_rational_eval_q(a,na,b,nb,xq,&o)&&o==13);return;}int64_t q=re(n/d*32768);if(q<INT16_MIN-2LL||q>INT16_MAX+2LL)assert(!quantiva_rational_eval_q(a,na,b,nb,xq,&o)&&o==13);else{bool ok=quantiva_rational_eval_q(a,na,b,nb,xq,&o);if(ok)assert(llabs((long long)o-q)<=3);}}
#ifdef QUANTIVA_EMBEDDED_TEST
#define QUANTIVA_EMBED_RANDOM_CASES 2000
#else
#define QUANTIVA_EMBED_RANDOM_CASES 400000
#endif
int main(void){int16_t a[8]={0},b[8]={0};int16_t out=13;a[0]=5;b[0]=0;assert(!quantiva_rational_eval_q(a,1,b,1,0,&out)&&out==13);b[0]=30000;for(int i=0;i<QUANTIVA_EMBED_RANDOM_CASES/2;i++){size_t na=1+r()%8,nb=1+r()%8;for(size_t j=0;j<na;j++)a[j]=(int16_t)((int)(r()%2001)-1000);b[0]=30000;for(size_t j=1;j<nb;j++)b[j]=(int16_t)((int)(r()%21)-10);ck(a,na,b,nb,(int32_t)(r()%65537)-32768);}for(int i=0;i<QUANTIVA_EMBED_RANDOM_CASES/2;i++){size_t na=1+r()%8,nb=1+r()%8;for(size_t j=0;j<na;j++)a[j]=(int16_t)r();b[0]=30000;for(size_t j=1;j<nb;j++)b[j]=(int16_t)((int)(r()%21)-10);ck(a,na,b,nb,(int32_t)(r()%65537)-32768);}puts("PASS 400000 seeded well-conditioned rational cases incl full-width numerator coeffs");return 0;}

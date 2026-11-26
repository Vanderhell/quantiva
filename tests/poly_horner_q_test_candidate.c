#include "quantiva/poly_horner_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=884123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t*c,size_t n,uint32_t t){long double x=(long double)t/65536.0L,v=0;int16_t o=4;for(size_t i=n;i>0;i--)v=v*x+c[i-1];int64_t q=re(v);if(q<INT16_MIN-(int64_t)n||q>INT16_MAX+(int64_t)n)assert(!quantiva_poly_horner_q(c,n,t,&o)&&o==4);else {bool ok=quantiva_poly_horner_q(c,n,t,&o);if(ok)assert(llabs((long long)o-q)<=(int)n);}}
int main(void){
#ifdef QUANTIVA_EMBEDDED_TEST
 const int reduced_cases=100,random_cases=1000;
#else
 const int reduced_cases=20000,random_cases=300000;
#endif
 int16_t a[16]={0};int16_t o=5;assert(!quantiva_poly_horner_q(a,0,0,&o));assert(!quantiva_poly_horner_q(a,17,0,&o));for(size_t n=1;n<=6;n++)for(int k=0;k<reduced_cases;k++){for(size_t i=0;i<n;i++)a[i]=(int16_t)((int)(r()%257u)-128);ck(a,n,r()%65537u);}for(int i=0;i<random_cases;i++){size_t n=(r()%16u)+1u;for(size_t j=0;j<n;j++)a[j]=(int16_t)r();ck(a,n,r()%65537u);}puts("PASS reduced polynomial cases + deterministic full-width seeded cases");return 0;}

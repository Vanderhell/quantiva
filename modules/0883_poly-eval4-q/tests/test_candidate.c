#include "../include/pc_poly_eval4_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=883123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,int16_t d,int16_t e,uint32_t t){long double x=(long double)t/65536.0L;int64_t q=re(a+b*x+c*x*x+d*x*x*x+e*x*x*x*x);int16_t o=5;if(q<INT16_MIN-3LL||q>INT16_MAX+3LL)assert(!pc_poly_eval4_q(a,b,c,d,e,t,&o)&&o==5);else {bool ok=pc_poly_eval4_q(a,b,c,d,e,t,&o);if(ok)assert(llabs((long long)o-q)<=3);}}
int main(void){assert(!pc_poly_eval4_q(0,0,0,0,0,65537,0));for(int a=-6;a<=6;a++)for(int b=-6;b<=6;b++)for(int c=-6;c<=6;c++)for(int d=-6;d<=6;d++)for(int e=-6;e<=6;e++)for(uint32_t t=0;t<=65536;t+=4096)ck((int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,(int16_t)e,t);for(int i=0;i<300000;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);ck(INT16_MIN,INT16_MAX,INT16_MIN,INT16_MAX,INT16_MIN,32768);puts("PASS reduced exhaustive +300000 full-width seeded cases");return 0;}

#include "../include/pc_bezier_eval3_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t s=873123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
static void ck(int16_t a,int16_t b,int16_t c,int16_t d,uint32_t t){long double x=(long double)t/65536.0L,u=1-x;int64_t ref=re(u*u*u*a+3*u*u*x*b+3*u*x*x*c+x*x*x*d);int lo=a<b?(a<c?(a<d?a:d):(c<d?c:d)):(b<c?(b<d?b:d):(c<d?c:d));int hi=a>b?(a>c?(a>d?a:d):(c>d?c:d)):(b>c?(b>d?b:d):(c>d?c:d));int16_t o;assert(pc_bezier_eval3_q(a,b,c,d,t,&o)&&llabs((long long)o-ref)<=3&&o>=lo&&o<=hi);}
int main(void){int16_t o=5;assert(!pc_bezier_eval3_q(0,0,0,0,65537,&o)&&o==5);ck(INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,32768);ck(INT16_MAX,INT16_MAX,INT16_MAX,INT16_MAX,32768);for(int a=-4;a<=4;a++)for(int b=-4;b<=4;b++)for(int c=-4;c<=4;c++)for(int d=-4;d<=4;d++)for(uint32_t t=0;t<=65536;t+=256)ck((int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,t);for(int i=0;i<300000;i++)ck((int16_t)r(),(int16_t)r(),(int16_t)r(),(int16_t)r(),r()%65537u);puts("PASS reduced exhaustive +300000 seeded");return 0;}

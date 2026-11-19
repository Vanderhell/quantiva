#include "../include/pc_bezier_eval2_q.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=872123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int64_t re(long double x){long double a=fabsl(x),q=floorl(a),z=a-q;int64_t v=(int64_t)q;if(z>0.5L||(z==0.5L&&(v&1)))v++;return x<0?-v:v;}
int main(void){int count=0;int16_t o=9;assert(!pc_bezier_eval2_q(1,2,3,65537,&o)&&o==9);assert(!pc_bezier_eval2_q(1,2,3,0,0));for(int a=-8;a<=8;a++)for(int b=-8;b<=8;b++)for(int c=-8;c<=8;c++)for(uint32_t t=0;t<=65536;t+=128){long double x=(long double)t/65536.0L;int64_t ref=re((1-x)*(1-x)*a+2*x*(1-x)*b+x*x*c);int lo=a<b?(a<c?a:c):(b<c?b:c),hi=a>b?(a>c?a:c):(b>c?b:c);assert(pc_bezier_eval2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&o)&&o==ref);assert(o>=lo&&o<=hi);count++;}for(int i=0;i<300000;i++){int16_t a=(int16_t)r(),b=(int16_t)r(),c=(int16_t)r();uint32_t t=r()%65537u;long double x=(long double)t/65536.0L;int64_t ref=re((1-x)*(1-x)*a+2*x*(1-x)*b+x*x*c);int lo=a<b?(a<c?a:c):(b<c?b:c),hi=a>b?(a>c?a:c):(b>c?b:c);assert(pc_bezier_eval2_q((int16_t)a,(int16_t)b,(int16_t)c,t,&o)&&o==ref);assert(o>=lo&&o<=hi);}printf("PASS reduced exhaustive=%d +300000 seeded\n",count);return 0;}

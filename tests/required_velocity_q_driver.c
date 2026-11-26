#include <stdio.h>
#include <stdint.h>
#include "quantiva/required_velocity_q.h"
int main(void){int32_t v,a,d,want,out;while(scanf("%d%d%d",&v,&a,&d)==3){if(scanf("%d",&want)!=1)return 2;out=123;if(!quantiva_required_velocity_q(v,a,d,&out)){if(want!=-1)return 1;}else if(want<0||out!=want)return 1;}return 0;}

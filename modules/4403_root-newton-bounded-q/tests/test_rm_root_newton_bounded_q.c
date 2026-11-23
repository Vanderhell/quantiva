#include <stddef.h>
#include "../include/pc_root_newton_bounded_q.h"
#include <assert.h>
#include <limits.h>

static void invalid(int32_t lo,int32_t hi,int32_t x,int32_t f,int32_t d,uint8_t q)
{
    int32_t out=123;
    pc_root_newton_bounded_q_status s=RM_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND;
    assert(!pc_root_newton_bounded_q(lo,hi,x,f,d,q,&out,&s));
    assert(out==123 && s==RM_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND);
}

int main(void)
{
    int32_t x;
    pc_root_newton_bounded_q_status s;
    assert(pc_root_newton_bounded_q(0,100,50,25,1,0,&x,&s));
    assert(x==25 && s==RM_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(pc_root_newton_bounded_q(0,100,50,25,1,1,&x,&s));
    assert(x==51 && s==RM_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(pc_root_newton_bounded_q(0,100,50,-25,1,0,&x,&s));
    assert(x==75 && s==RM_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(pc_root_newton_bounded_q(0,100,50,1,2,0,&x,&s));
    assert(x==51 && s==RM_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(pc_root_newton_bounded_q(INT32_MIN,INT32_MAX,0,INT32_MIN,INT32_MIN,0,&x,&s));
    assert(x==-1 && s==RM_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(pc_root_newton_bounded_q(-10,10,3,0,0,31,&x,&s));
    assert(x==3 && s==RM_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND);
    assert(pc_root_newton_bounded_q(0,1,0,1,1,0,&x,&s));
    assert(x==0 && s==RM_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED);
    assert(pc_root_newton_bounded_q(0,2,1,1,2,0,&x,&s));
    assert(x==1 && s==RM_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED);
    invalid(0,10,5,1,0,0);
    invalid(0,10,11,1,1,0);
    invalid(0,10,5,1,1,32);
    invalid(1,1,1,0,0,0);
    assert(!pc_root_newton_bounded_q(0,10,5,1,1,0,NULL,&s));
    assert(!pc_root_newton_bounded_q(0,10,5,1,1,0,&x,NULL));
    return 0;
}

#include "quantiva/root_newton_bounded_q.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>

static void invalid(int32_t lo,int32_t hi,int32_t x,int32_t f,int32_t d,uint8_t q)
{
    int32_t out=123;
    quantiva_root_newton_bounded_q_status s=QUANTIVA_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND;
    assert(!quantiva_root_newton_bounded_q(lo,hi,x,f,d,q,&out,&s));
    assert(out==123 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND);
}

int main(void)
{
    int32_t x;
    quantiva_root_newton_bounded_q_status s;
    assert(quantiva_root_newton_bounded_q(0,100,50,25,1,0,&x,&s));
    assert(x==25 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(quantiva_root_newton_bounded_q(0,100,50,25,1,1,&x,&s));
    assert(x==51 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(quantiva_root_newton_bounded_q(0,100,50,-25,1,0,&x,&s));
    assert(x==75 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(quantiva_root_newton_bounded_q(0,100,50,1,2,0,&x,&s));
    assert(x==51 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_MIDPOINT_FALLBACK);
    assert(quantiva_root_newton_bounded_q(INT32_MIN,INT32_MAX,0,INT32_MIN,INT32_MIN,0,&x,&s));
    assert(x==-1 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_NEWTON_POINT);
    assert(quantiva_root_newton_bounded_q(-10,10,3,0,0,31,&x,&s));
    assert(x==3 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_ROOT_FOUND);
    assert(quantiva_root_newton_bounded_q(0,1,0,1,1,0,&x,&s));
    assert(x==0 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED);
    assert(quantiva_root_newton_bounded_q(0,2,1,1,2,0,&x,&s));
    assert(x==1 && s==QUANTIVA_ROOT_NEWTON_BOUNDED_Q_GRID_EXHAUSTED);
    invalid(0,10,5,1,0,0);
    invalid(0,10,11,1,1,0);
    invalid(0,10,5,1,1,32);
    invalid(1,1,1,0,0,0);
    assert(!quantiva_root_newton_bounded_q(0,10,5,1,1,0,NULL,&s));
    assert(!quantiva_root_newton_bounded_q(0,10,5,1,1,0,&x,NULL));
    return 0;
}

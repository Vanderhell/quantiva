#include "quantiva/root_bisect_step_q.h"
#include "quantiva/range_center_i32.h"
#include <assert.h>
#include <limits.h>

int main(void)
{
    quantiva_root_bisect_state_q s={0,8,-1,1},n={99,98,97,96};
    quantiva_root_bisect_status_q status=QUANTIVA_ROOT_BISECT_GRID_EXHAUSTED;
    int32_t mid;
    assert(quantiva_root_bisect_step_q(&s,1,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_CONTINUE && n.lo_q==0 && n.hi_q==4);
    assert(n.f_lo_q==-1 && n.f_hi_q==1);
    s=(quantiva_root_bisect_state_q){0,8,-1,1};
    assert(quantiva_root_bisect_step_q(&s,-1,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_CONTINUE && n.lo_q==4 && n.hi_q==8);
    assert(n.f_lo_q==-1 && n.f_hi_q==1);
    assert(quantiva_root_bisect_step_q(&s,0,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_ROOT_FOUND && n.lo_q==4 && n.hi_q==4);
    s=(quantiva_root_bisect_state_q){-4,8,0,1};
    assert(quantiva_root_bisect_step_q(&s,0,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_ROOT_FOUND && n.lo_q==-4 && n.hi_q==-4);
    s=(quantiva_root_bisect_state_q){4,5,-1,1};
    assert(quantiva_root_bisect_step_q(&s,1,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_GRID_EXHAUSTED && n.lo_q==4 && n.hi_q==5);
    assert(quantiva_root_bisect_step_q(&s,0,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_ROOT_FOUND && n.lo_q==4 && n.hi_q==4);
    s=(quantiva_root_bisect_state_q){INT32_MIN,INT32_MAX,-1,1};
    assert(quantiva_range_center_i32(s.lo_q,s.hi_q,&mid) && mid==-1);
    assert(quantiva_root_bisect_step_q(&s,1,&n,&status));
    assert(status==QUANTIVA_ROOT_BISECT_CONTINUE && n.hi_q==-1);
    s=(quantiva_root_bisect_state_q){0,8,1,2}; n=(quantiva_root_bisect_state_q){9,10,11,12};
    status=QUANTIVA_ROOT_BISECT_ROOT_FOUND;
    assert(!quantiva_root_bisect_step_q(&s,1,&n,&status));
    assert(n.lo_q==9 && n.hi_q==10 && n.f_lo_q==11 && n.f_hi_q==12);
    assert(status==QUANTIVA_ROOT_BISECT_ROOT_FOUND);
    assert(!quantiva_root_bisect_step_q(&s,1,0,&status));
    assert(!quantiva_root_bisect_step_q(&s,1,&n,0));
    s=(quantiva_root_bisect_state_q){8,0,-1,1};
    assert(!quantiva_root_bisect_step_q(&s,0,&n,&status));
    s=(quantiva_root_bisect_state_q){3,3,-1,1};
    assert(!quantiva_root_bisect_step_q(&s,1,&n,&status));
    s=(quantiva_root_bisect_state_q){65536,131072,-1,1};
    for (;;) {
        int64_t target=2LL*65536LL*65536LL;
        int64_t square;
        int32_t fm;
        assert(quantiva_range_center_i32(s.lo_q,s.hi_q,&mid));
        square=(int64_t)mid*mid;
        fm=square<target?-1:(square>target?1:0);
        assert(quantiva_root_bisect_step_q(&s,fm,&n,&status));
        assert((int64_t)n.lo_q*n.lo_q<target);
        assert((int64_t)n.hi_q*n.hi_q>target);
        if (status==QUANTIVA_ROOT_BISECT_GRID_EXHAUSTED) break;
        assert(status==QUANTIVA_ROOT_BISECT_CONTINUE);
        s=n;
    }
    assert(n.hi_q-n.lo_q==1);
    return 0;
}

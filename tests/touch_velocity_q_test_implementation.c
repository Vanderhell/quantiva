#include "quantiva/touch_velocity_q.h"

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stddef.h>

static int64_t oracle_rate(int32_t start, int32_t current, uint32_t elapsed)
{
    int64_t n = ((int64_t)current - start) * INT64_C(1000000);
    uint64_t mag = n < 0 ? (uint64_t)(-n) : (uint64_t)n;
    uint64_t q = mag / elapsed, r = mag % elapsed;
    if (r > elapsed - r || (r == elapsed - r && (q & 1u))) ++q;
    return n < 0 ? -(int64_t)q : (int64_t)q;
}

int main(void)
{
    int32_t vx=111,vy=222;
    int32_t delta;
    uint32_t elapsed;
    uint32_t state=UINT32_C(0x3719A4D3);
    unsigned i;
    assert(quantiva_touch_velocity_q(0,0,65536,-131072,0,2000000,&vx,&vy));
    assert(vx==32768&&vy==-65536);
    assert(quantiva_touch_velocity_q(0,0,1,3,0,2000000,&vx,&vy));
    assert(vx==0&&vy==2);
    assert(quantiva_touch_velocity_q(0,0,-3,0,0,2000000,&vx,&vy));
    assert(vx==-2&&vy==0);
    assert(quantiva_touch_velocity_q(0,0,64,-32,UINT32_MAX-15u,16u,&vx,&vy));
    assert(vx==2000000 && vy==-1000000);
    vx=111;vy=222;
    assert(!quantiva_touch_velocity_q(0,0,1,1,7,7,&vx,&vy)&&vx==111&&vy==222);
    assert(!quantiva_touch_velocity_q(INT32_MIN,0,INT32_MAX,0,0,1,&vx,&vy)&&vx==111&&vy==222);
    assert(!quantiva_touch_velocity_q(0,INT32_MIN,0,INT32_MAX,0,1,&vx,&vy)&&vx==111&&vy==222);
    assert(!quantiva_touch_velocity_q(0,0,0,0,0,1,&vx,&vx));
    assert(!quantiva_touch_velocity_q(0,0,0,0,0,1,&vx,NULL));

    for(delta=-32;delta<=32;++delta)
        for(elapsed=1;elapsed<=64u;++elapsed){
            assert(quantiva_touch_velocity_q(0,0,delta,-delta,0,elapsed,&vx,&vy));
            assert(vx==oracle_rate(0,delta,elapsed));
            assert(vy==oracle_rate(0,-delta,elapsed));
        }

    for(i=0;i<100000u;++i){
        int32_t sx,sy,cx,cy;
        uint32_t random_elapsed;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);sx=(int32_t)state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);sy=(int32_t)state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);cx=(int32_t)state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);cy=(int32_t)state;
        state=state*UINT32_C(1664525)+UINT32_C(1013904223);random_elapsed=(state|1u);
        {
            int64_t qx=oracle_rate(sx,cx,random_elapsed), qy=oracle_rate(sy,cy,random_elapsed);
            int valid_x=qx>=INT32_MIN&&qx<=INT32_MAX;
            int valid_y=qy>=INT32_MIN&&qy<=INT32_MAX;
            vx=111;vy=222;
            if(valid_x&&valid_y){
                assert(quantiva_touch_velocity_q(sx,sy,cx,cy,0,random_elapsed,&vx,&vy));
                assert(vx==qx&&vy==qy);
            }else{
                assert(!quantiva_touch_velocity_q(sx,sy,cx,cy,0,random_elapsed,&vx,&vy));
                assert(vx==111&&vy==222);
            }
        }
    }
    return 0;
}

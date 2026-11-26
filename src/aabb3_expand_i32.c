#include "quantiva/aabb3_expand_i32.h"
#include <stddef.h>
#include "quantiva/range_expand_i32.h"

bool quantiva_aabb3_expand_i32(int32_t x0,int32_t y0,int32_t z0,
                         int32_t x1,int32_t y1,int32_t z1,uint32_t amount,
                         int32_t out[6])
{
    int32_t lx,ly,lz,ux,uy,uz;
    if(out==NULL) return false;
    if(!quantiva_range_expand_i32(x0,x1,amount,&lx,&ux)||
       !quantiva_range_expand_i32(y0,y1,amount,&ly,&uy)||
       !quantiva_range_expand_i32(z0,z1,amount,&lz,&uz)) return false;
    out[0]=lx;out[1]=ly;out[2]=lz;out[3]=ux;out[4]=uy;out[5]=uz;
    return true;
}

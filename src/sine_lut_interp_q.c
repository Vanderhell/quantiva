#include "quantiva/sine_lut_interp_q.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool quantiva_sine_lut_interp_q(const int32_t *table,uint32_t count,uint32_t phase_q0_32,int32_t *value)
{
    uint64_t scaled;
    uint32_t index,fraction,next;
    int64_t weighted,result;
    uint64_t magnitude,step;
    uint32_t remainder;
    if(table==NULL||value==NULL||count==0u)return false;
    scaled=(uint64_t)phase_q0_32*count;
    index=(uint32_t)(scaled>>32);
    fraction=(uint32_t)scaled;
    next=(index+1u==count)?0u:index+1u;
    weighted=(int64_t)table[index]*(int64_t)(UINT64_C(0x100000000)-fraction)+(int64_t)table[next]*(int64_t)fraction;
    magnitude=weighted<0?(uint64_t)(-(weighted+1))+1u:(uint64_t)weighted;
    step=magnitude>>32;
    remainder=(uint32_t)magnitude;
    if(remainder>UINT32_C(0x80000000)||(remainder==UINT32_C(0x80000000)&&(step&1u)))++step;
    result=weighted<0?-(int64_t)step:(int64_t)step;
    *value=(int32_t)result;
    return true;
}

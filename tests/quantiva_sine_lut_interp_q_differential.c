#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include <quantiva/sine_lut_interp_q.h>

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); return 1; } } while (0)
static uint32_t state = UINT32_C(0x46a91d2b);
static uint32_t next_u32(void)
{
    uint32_t x=state; x^=x<<13; x^=x>>17; x^=x<<5; state=x; return x;
}
static int32_t next_i32(void)
{
    return (int32_t)((int64_t)next_u32()-INT64_C(2147483648));
}
/* Independent high-precision reference: map phase to turns, then interpolate. */
static int32_t reference(const int32_t *table, uint32_t count, uint32_t phase)
{
    long double turns=(long double)phase/4294967296.0L;
    long double position=turns*(long double)count;
    uint32_t index=(uint32_t)position;
    uint32_t next=(index+1u==count)?0u:index+1u;
    long double fraction=position-(long double)index;
    long double value=(long double)table[index]*(1.0L-fraction)+
                      (long double)table[next]*fraction;
    int negative=value<0.0L;
    long double magnitude=negative?-value:value;
    uint64_t whole=(uint64_t)magnitude;
    long double remainder=magnitude-(long double)whole;
    if (remainder>0.5L || (remainder==0.5L && (whole&1u)!=0u)) ++whole;
    int64_t signed_value=negative?-(int64_t)whole:(int64_t)whole;
    return (int32_t)signed_value;
}
int main(void)
{
    int32_t table[16],got,expected;
    uint32_t trial,i,count,phase;
    static const uint32_t phases[]={0u,1u,UINT32_C(0x3fffffff),UINT32_C(0x40000000),
        UINT32_C(0x7fffffff),UINT32_C(0x80000000),UINT32_C(0xbfffffff),
        UINT32_C(0xc0000000),UINT32_MAX};
    for(trial=0;trial<100000u;++trial){
        count=1u+next_u32()%16u;
        for(i=0;i<count;++i)table[i]=next_i32();
        phase=next_u32(); expected=reference(table,count,phase); got=INT32_C(0x12345678);
        CHECK(quantiva_sine_lut_interp_q(table,count,phase,&got));
        CHECK(got==expected);
    }
    {
        int32_t ties_even_low[2]={0,1},ties_odd_low[2]={1,2};
        int32_t ties_neg_even[2]={-1,-2},ties_neg_odd[2]={-2,-3};
        CHECK(quantiva_sine_lut_interp_q(ties_even_low,2u,UINT32_C(0x40000000),&got)&&got==0);
        CHECK(quantiva_sine_lut_interp_q(ties_odd_low,2u,UINT32_C(0x40000000),&got)&&got==2);
        CHECK(quantiva_sine_lut_interp_q(ties_neg_even,2u,UINT32_C(0x40000000),&got)&&got==-2);
        CHECK(quantiva_sine_lut_interp_q(ties_neg_odd,2u,UINT32_C(0x40000000),&got)&&got==-2);
    }
    for(i=0;i<sizeof(phases)/sizeof(phases[0]);++i){
        int32_t extrema[4]={INT32_MIN,INT32_MAX,INT32_MIN,INT32_MAX};
        expected=reference(extrema,4u,phases[i]);
        CHECK(quantiva_sine_lut_interp_q(extrema,4u,phases[i],&got)); CHECK(got==expected);
    }
    {int32_t constant[1]={INT32_MIN};
      CHECK(quantiva_sine_lut_interp_q(constant,1u,UINT32_MAX,&got)&&got==INT32_MIN);}
    got=INT32_C(0x12345678);
    CHECK(!quantiva_sine_lut_interp_q(NULL,4u,0u,&got)&&got==INT32_C(0x12345678));
    CHECK(!quantiva_sine_lut_interp_q(table,0u,0u,&got)&&got==INT32_C(0x12345678));
    CHECK(!quantiva_sine_lut_interp_q(table,4u,0u,NULL));
    puts("PASS: 100000 seeded phase vectors, wrap/extrema and nearest-even ties");
    return 0;
}

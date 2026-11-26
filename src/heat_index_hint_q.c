#include "quantiva/heat_index_hint_q.h"
#include <stddef.h>

#define Q16 UINT64_C(65536)
#define Q32 INT64_C(4294967296)

static int64_t div_even(int64_t n, int64_t d)
{
    uint64_t m = n < 0 ? (uint64_t)(-n) : (uint64_t)n;
    uint64_t ud = (uint64_t)d;
    uint64_t q = m / ud;
    uint64_t r = m % ud;
    if (r > ud-r || (r == ud-r && (q & 1u) != 0u)) ++q;
    return n < 0 ? -(int64_t)q : (int64_t)q;
}

static int64_t mul_q16(int64_t a, int64_t b)
{
    return div_even(a*b, (int64_t)Q16);
}

static int64_t mul_coeff(int64_t coeff_q32, int64_t term_q16)
{
    return div_even(coeff_q32*term_q16, Q32);
}

static uint64_t isqrt_u64(uint64_t n)
{
    uint64_t result = 0u;
    uint64_t bit = UINT64_C(1) << 62u;
    while (bit > n) bit >>= 2u;
    while (bit != 0u) {
        if (n >= result + bit) {
            n -= result + bit;
            result = (result >> 1u) + bit;
        } else {
            result >>= 1u;
        }
        bit >>= 2u;
    }
    return result;
}

bool quantiva_heat_index_hint_q(int16_t air_temperature_centi_f,
                          uint16_t relative_humidity_bp,
                          int16_t *heat_index_centi_f)
{
    int64_t t, r, simple, hi, t2, r2, tr, t2r, tr2, t2r2;
    int64_t adjustment;
    if (heat_index_centi_f == NULL || air_temperature_centi_f < 4000 ||
        air_temperature_centi_f > 11200 || relative_humidity_bp > 10000u) {
        return false;
    }
    t = div_even((int64_t)air_temperature_centi_f*(int64_t)Q16, 100);
    r = div_even((int64_t)relative_humidity_bp*(int64_t)Q16, 100);

    /* NWS preliminary simple estimate, averaged with air temperature. */
    simple = div_even(t + INT64_C(61)*(int64_t)Q16 +
        mul_coeff(INT64_C(5153960755), t - INT64_C(68)*(int64_t)Q16) +
        mul_coeff(INT64_C(403726926), r), 2);
    simple = div_even(simple + t, 2);
    if (simple < INT64_C(80)*(int64_t)Q16) {
        hi = simple;
    } else {
        t2 = mul_q16(t,t); r2 = mul_q16(r,r); tr = mul_q16(t,r);
        t2r = mul_q16(t2,r); tr2 = mul_q16(t,r2); t2r2 = mul_q16(t2,r2);
        hi = mul_coeff(INT64_C(-182016419037), (int64_t)Q16) +
             mul_coeff(INT64_C(8800453402), t) +
             mul_coeff(INT64_C(43565276077), r) +
             mul_coeff(INT64_C(-965317136), tr) +
             mul_coeff(INT64_C(-29368256), t2) +
             mul_coeff(INT64_C(-235437952), r2) +
             mul_coeff(INT64_C(5277398), t2r) +
             mul_coeff(INT64_C(3662834), tr2) +
             mul_coeff(INT64_C(-8547), t2r2);

        adjustment = 0;
        if (relative_humidity_bp < 1300u && t > INT64_C(80)*(int64_t)Q16 &&
            t <= INT64_C(112)*(int64_t)Q16) {
            int64_t distance = t - INT64_C(95)*(int64_t)Q16;
            if (distance < 0) distance = -distance;
            {
                int64_t radicand = div_even((INT64_C(17)*(int64_t)Q16)-distance,
                                            INT64_C(17));
                uint64_t root = isqrt_u64((uint64_t)radicand*Q16);
                adjustment -= mul_q16(div_even(INT64_C(13)*(int64_t)Q16-r,
                                               INT64_C(4)), (int64_t)root);
            }
        }
        if (relative_humidity_bp > 8500u && t > INT64_C(80)*(int64_t)Q16 &&
            t <= INT64_C(87)*(int64_t)Q16) {
            adjustment += mul_q16(div_even(r-INT64_C(85)*(int64_t)Q16,
                                           INT64_C(10)),
                div_even(INT64_C(87)*(int64_t)Q16-t, INT64_C(5)));
        }
        hi += adjustment;
    }
    *heat_index_centi_f = (int16_t)div_even(hi*100, (int64_t)Q16);
    return true;
}

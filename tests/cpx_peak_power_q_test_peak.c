#include <quantiva/cpx_peak_power_q.h>
#include <limits.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    static const quantiva_cpx_q samples[4] = {{3,4},{0,0},{-5,0},{1,1}};
    static const quantiva_cpx_q extremes[2] = {
        {INT32_MAX,0},{INT32_MIN,INT32_MIN}
    };
    uint64_t peak = 99u;
    CHECK(quantiva_cpx_peak_power_q(samples, 4u, &peak) && peak == 25u);
    CHECK(quantiva_cpx_peak_power_q(extremes, 2u, &peak) && peak == (UINT64_C(1) << 63));
    peak = 99u;
    CHECK(!quantiva_cpx_peak_power_q(samples, 0u, &peak) && peak == 99u);
    CHECK(!quantiva_cpx_peak_power_q(NULL, 1u, &peak) && peak == 99u);
    CHECK(!quantiva_cpx_peak_power_q(samples, 4u, NULL));
    return 0;
}

#include <quantiva/cpx_rms_q.h>
#include <limits.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    static const quantiva_cpx_q sample[1] = {{3,4}};
    static const quantiva_cpx_q tie_even_up[4] = {{3,0},{0,0},{0,0},{0,0}};
    static const quantiva_cpx_q tie_odd_up[4] = {{7,0},{0,0},{0,0},{0,0}};
    static const quantiva_cpx_q tie_odd_down[4] = {{5,0},{0,0},{0,0},{0,0}};
    static const quantiva_cpx_q tie_odd_up_to_even[4] = {{9,0},{0,0},{0,0},{0,0}};
    static const quantiva_cpx_q endpoint[1] = {{INT32_MIN,INT32_MIN}};
    uint32_t rms = 99u;
    CHECK(quantiva_cpx_rms_q(sample, 1u, &rms) && rms == 5u);
    CHECK(quantiva_cpx_rms_q(tie_even_up, 4u, &rms) && rms == 2u);
    CHECK(quantiva_cpx_rms_q(tie_odd_up, 4u, &rms) && rms == 4u);
    CHECK(quantiva_cpx_rms_q(tie_odd_down, 4u, &rms) && rms == 2u);
    CHECK(quantiva_cpx_rms_q(tie_odd_up_to_even, 4u, &rms) && rms == 4u);
    CHECK(quantiva_cpx_rms_q(endpoint, 1u, &rms) && rms == UINT32_C(3037000500));
    rms = 99u;
    CHECK(!quantiva_cpx_rms_q(sample, 0u, &rms) && rms == 99u);
    CHECK(!quantiva_cpx_rms_q(NULL, 1u, &rms) && rms == 99u);
    CHECK(!quantiva_cpx_rms_q(sample, 1u, NULL));
    return 0;
}

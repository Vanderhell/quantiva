#include "quantiva/ratio_from_q.h"
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t n = 77u; uint64_t d = 88u;
    CHECK(quantiva_ratio_from_q(0u, 32u, &n, &d) && n == 0u && d == 1u);
    CHECK(quantiva_ratio_from_q(7u, 3u, &n, &d) && n == 7u && d == 8u);
    CHECK(quantiva_ratio_from_q(12u, 3u, &n, &d) && n == 3u && d == 2u);
    CHECK(quantiva_ratio_from_q(UINT32_MAX, 32u, &n, &d) && n == UINT32_MAX && d == (UINT64_C(1) << 32));
    n = 77u; d = 88u;
    CHECK(!quantiva_ratio_from_q(1u, 33u, &n, &d) && n == 77u && d == 88u);
    CHECK(!quantiva_ratio_from_q(1u, 1u, 0, &d));
    CHECK(!quantiva_ratio_from_q(1u, 1u, &n, 0));
    n = 77u;
    CHECK(!quantiva_ratio_from_q(1u, 1u, &n, (uint64_t *)&n) && n == 77u);
    return 0;
}

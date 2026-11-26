#include "quantiva/ratio_to_q.h"
#include <limits.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t q = 77;
    CHECK(quantiva_ratio_to_q(1, 2, 16, &q) && q == 32768);
    CHECK(quantiva_ratio_to_q(1, 3, 0, &q) && q == 0);
    CHECK(quantiva_ratio_to_q(3, 2, 0, &q) && q == 2);
    CHECK(quantiva_ratio_to_q(5, 2, 0, &q) && q == 2);
    q = 77;
    CHECK(!quantiva_ratio_to_q(1, 0, 8, &q) && q == 77);
    CHECK(!quantiva_ratio_to_q(UINT32_MAX, 1, 1, &q) && q == 77);
    CHECK(!quantiva_ratio_to_q(1, 2, 33, &q) && q == 77);
    CHECK(!quantiva_ratio_to_q(1, 1, 0, 0));
    return 0;
}

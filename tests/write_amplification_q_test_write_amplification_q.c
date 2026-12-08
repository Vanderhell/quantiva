#include <quantiva/write_amplification_q.h>

#include <limits.h>
#include <stddef.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    uint32_t q = 123u;

    CHECK(quantiva_write_amplification_q(15u, 10u, &q) && q == 98304u);
    CHECK(quantiva_write_amplification_q(10u, 10u, &q) && q == 65536u);
    CHECK(quantiva_write_amplification_q(1u, 131072u, &q) && q == 0u);
    CHECK(quantiva_write_amplification_q(3u, 131072u, &q) && q == 2u);
    CHECK(quantiva_write_amplification_q(UINT32_MAX, UINT32_MAX, &q) && q == 65536u);
    CHECK(quantiva_write_amplification_q(65535u, 1u, &q) && q == UINT32_C(0xffff0000));

    q = 123u;
    CHECK(!quantiva_write_amplification_q(1u, 0u, &q) && q == 123u);
    CHECK(!quantiva_write_amplification_q(65536u, 1u, &q) && q == 123u);
    CHECK(!quantiva_write_amplification_q(1u, 1u, NULL));

    return 0;
}

#include <quantiva/goodput_q.h>

#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    uint32_t out = 123u;
    CHECK(quantiva_goodput_q(1u, 131072u, 1u, &out) && out == 0u);
    CHECK(quantiva_goodput_q(3u, 131072u, 1u, &out) && out == 2u);
    CHECK(quantiva_goodput_q(65535u, 1u, 1u, &out) &&
          out == UINT32_C(4294901760));
    CHECK(quantiva_goodput_q(0u, 1u, UINT32_MAX, &out) && out == 0u);

    out = 123u;
    CHECK(!quantiva_goodput_q(1u, 0u, 1u, &out) && out == 123u);
    CHECK(!quantiva_goodput_q(1u, 1u, 0u, &out) && out == 123u);
    CHECK(!quantiva_goodput_q(65536u, 1u, 65536u, &out) && out == 123u);
    CHECK(!quantiva_goodput_q(1u, 1u, 1u, NULL));
    return 0;
}

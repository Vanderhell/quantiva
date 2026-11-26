#include "quantiva/quantize_unsigned_u32.h"
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t out = 77u;
    CHECK(quantiva_quantize_unsigned_u32(5u, 2u, &out) && out == 4u);
    CHECK(quantiva_quantize_unsigned_u32(7u, 2u, &out) && out == 8u);
    CHECK(quantiva_quantize_unsigned_u32(UINT32_MAX, 3u, &out) && out == UINT32_MAX);
    CHECK(quantiva_quantize_unsigned_u32(UINT32_MAX - 1u, 2u, &out) && out == UINT32_MAX - 1u);
    out = 77u;
    CHECK(!quantiva_quantize_unsigned_u32(UINT32_MAX, 2u, &out) && out == 77u);
    CHECK(!quantiva_quantize_unsigned_u32(1u, 0u, &out) && out == 77u);
    CHECK(!quantiva_quantize_unsigned_u32(1u, 1u, 0));
    return 0;
}

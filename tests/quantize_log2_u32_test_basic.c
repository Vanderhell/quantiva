#include "quantiva/quantize_log2_u32.h"
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t out = 77u;
    CHECK(!quantiva_quantize_log2_u32(0u, &out) && out == 77u);
    CHECK(quantiva_quantize_log2_u32(1u, &out) && out == 1u);
    CHECK(quantiva_quantize_log2_u32(2u, &out) && out == 2u);
    CHECK(quantiva_quantize_log2_u32(3u, &out) && out == 4u);
    CHECK(quantiva_quantize_log2_u32(5u, &out) && out == 4u);
    CHECK(quantiva_quantize_log2_u32(6u, &out) && out == 8u);
    CHECK(quantiva_quantize_log2_u32(UINT32_C(0x80000000), &out) && out == UINT32_C(0x80000000));
    out = 77u;
    CHECK(!quantiva_quantize_log2_u32(UINT32_MAX, &out) && out == 77u);
    CHECK(!quantiva_quantize_log2_u32(1u, 0));
    return 0;
}

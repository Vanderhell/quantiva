#include "quantiva/quantize_pow2_u32.h"
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t out = 77u;
    CHECK(quantiva_quantize_pow2_u32(5u, 1u, &out) && out == 4u);
    CHECK(quantiva_quantize_pow2_u32(7u, 1u, &out) && out == 8u);
    CHECK(quantiva_quantize_pow2_u32(UINT32_MAX, 0u, &out) && out == UINT32_MAX);
    CHECK(quantiva_quantize_pow2_u32(UINT32_C(0xc0000000), 30u, &out) && out == UINT32_C(0xc0000000));
    out = 77u;
    CHECK(!quantiva_quantize_pow2_u32(UINT32_MAX, 30u, &out) && out == 77u);
    out = 77u;
    CHECK(!quantiva_quantize_pow2_u32(UINT32_MAX, 31u, &out) && out == 77u);
    CHECK(!quantiva_quantize_pow2_u32(1u, 32u, &out) && out == 77u);
    CHECK(!quantiva_quantize_pow2_u32(1u, 1u, 0));
    return 0;
}

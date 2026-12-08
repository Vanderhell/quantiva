#include <quantiva/mod_lerp_u32.h>
#include <stdint.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    uint32_t v = 77u;
    CHECK(quantiva_mod_lerp_u32(10u, 20u, 0u, &v) && v == 10u);
    CHECK(quantiva_mod_lerp_u32(10u, 20u, UINT64_C(1) << 31, &v) && v == 15u);
    CHECK(quantiva_mod_lerp_u32(10u, 21u, UINT64_C(1) << 31, &v) && v == 15u);
    CHECK(quantiva_mod_lerp_u32(UINT32_MAX - 3u, 4u, UINT64_C(1) << 31, &v) && v == 0u);
    CHECK(quantiva_mod_lerp_u32(0u, UINT32_MAX, UINT64_C(1) << 32, &v) && v == UINT32_MAX);
    v = 77u;
    CHECK(!quantiva_mod_lerp_u32(1u, 2u, (UINT64_C(1) << 32) + 1u, &v) && v == 77u);
    CHECK(!quantiva_mod_lerp_u32(1u, 2u, 0u, 0));
    return 0;
}

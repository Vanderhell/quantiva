#include "quantiva/harvest_storage_margin.h"

#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t state = UINT32_C(0x4674e8a1);

static uint32_t next_u32(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static uint64_t ceil_div_u64(uint64_t value, uint64_t divisor)
{
    return value / divisor + (value % divisor != 0u);
}

static int64_t reference_margin(uint32_t c, uint32_t v, uint32_t floor_v,
                                uint32_t load, uint32_t duration, uint32_t eta)
{
    uint64_t voltage_square_difference =
        (uint64_t)v * v - (uint64_t)floor_v * floor_v;
    uint64_t recoverable = ((uint64_t)c * voltage_square_difference) / 2000u;
    uint64_t load_product = (uint64_t)load * duration;
    uint64_t conservative_cost = ceil_div_u64(load_product, eta) * 1000u;
    /* Algebraically equivalent to ceil(load*duration*1000/eta), while
     * keeping the reference's first rounding step explicit. */
    uint64_t remainder = load_product % eta;
    if (remainder != 0u) {
        conservative_cost -= 1000u;
        conservative_cost += ceil_div_u64(remainder * 1000u, eta);
    }
    return (int64_t)recoverable - (int64_t)conservative_cost;
}

int main(void)
{
    int64_t margin = INT64_C(0x12345678);
    uint32_t i;
    CHECK(quantiva_harvest_storage_margin_uJ(1000u, 5000u, 3000u,
          100u, 1000u, 1000u, &margin) && margin == INT64_C(7900000));
    CHECK(quantiva_harvest_storage_margin_uJ(1000000u, 100000u, 0u,
          1000000u, 1000000u, 1u, &margin));
    CHECK(margin == reference_margin(1000000u, 100000u, 0u,
                                     1000000u, 1000000u, 1u));
    margin = INT64_C(0x12345678);
    CHECK(!quantiva_harvest_storage_margin_uJ(0u, 100u, 0u, 0u, 0u, 1u, &margin));
    CHECK(margin == INT64_C(0x12345678));
    CHECK(!quantiva_harvest_storage_margin_uJ(1u, 10u, 10u, 0u, 0u, 1u, &margin));
    CHECK(margin == INT64_C(0x12345678));
    CHECK(!quantiva_harvest_storage_margin_uJ(1u, 10u, 0u, 0u, 0u, 0u, &margin));
    CHECK(margin == INT64_C(0x12345678));
    CHECK(!quantiva_harvest_storage_margin_uJ(1u, 100001u, 0u, 0u, 0u, 1u, &margin));
    CHECK(margin == INT64_C(0x12345678));
    CHECK(!quantiva_harvest_storage_margin_uJ(1u, 1u, 0u, 0u, 0u, 1u, 0));

    for (i = 0u; i < 100000u; ++i) {
        uint32_t c = next_u32() % 1000000u + 1u;
        uint32_t v = next_u32() % 100000u + 1u;
        uint32_t f = next_u32() % v;
        uint32_t load = next_u32() % 1000001u;
        uint32_t duration = next_u32() % 1000001u;
        uint32_t eta = next_u32() % 1000u + 1u;
        int64_t expected = reference_margin(c, v, f, load, duration, eta);
        CHECK(quantiva_harvest_storage_margin_uJ(c, v, f, load, duration, eta, &margin));
        CHECK(margin == expected);
    }
    return 0;
}

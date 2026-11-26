#include <stddef.h>
#include "quantiva/queue_age_max_u32.h"
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)

int main(void)
{
    uint32_t result = UINT32_C(0xA5A5A5A5);
    const uint32_t wrap_ticks[] = {UINT32_MAX - 1u, 1u};
    CHECK(quantiva_queue_age_max_u32(3u, wrap_ticks, 2u, &result) && result == 5u);
    CHECK(!quantiva_queue_age_max_u32(0u, wrap_ticks, 0u, &result));
    CHECK(result == 5u);
    CHECK(!quantiva_queue_age_max_u32(0u, wrap_ticks, 2u, NULL));
    const uint32_t half_tick[] = {UINT32_C(0x80000000)};
    CHECK(!quantiva_queue_age_max_u32(0u, half_tick, 1u, &result));
    CHECK(result == 5u);
    const uint32_t max_valid[] = {UINT32_C(0x80000001)};
    CHECK(quantiva_queue_age_max_u32(0u, max_valid, 1u, &result));
    CHECK(result == UINT32_C(0x7FFFFFFF));

    for (uint32_t now = 0u; now < 16u; ++now) {
        for (uint32_t a = 0u; a < 16u; ++a) {
            for (uint32_t b = 0u; b < 16u; ++b) {
                for (uint32_t c = 0u; c < 16u; ++c) {
                    const uint32_t ticks[] = {now - a, now - b, now - c};
                    const uint32_t expected = a > b ? (a > c ? a : c) : (b > c ? b : c);
                    CHECK(quantiva_queue_age_max_u32(now, ticks, 3u, &result));
                    CHECK(result == expected);
                }
            }
        }
    }

    uint32_t state = UINT32_C(0x1750A6E);
    uint32_t ticks[8];
    for (uint32_t trial = 0u; trial < UINT32_C(100000); ++trial) {
        state ^= state << 13u; state ^= state >> 17u; state ^= state << 5u;
        const uint32_t now = state;
        const size_t count = (size_t)(trial % 8u) + 1u;
        uint32_t max_age = 0u;
        for (size_t i = 0u; i < count; ++i) {
            state ^= state << 13u; state ^= state >> 17u; state ^= state << 5u;
            const uint32_t age = state & UINT32_C(0x7FFFFFFF);
            ticks[i] = now - age;
            if (age > max_age) max_age = age;
        }
        CHECK(quantiva_queue_age_max_u32(now, ticks, count, &result));
        CHECK(result == max_age);
    }
    return 0;
}

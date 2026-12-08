#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <quantiva/range_expand_i32.h>

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); return 1; \
} } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int32_t as_i32(uint32_t x)
{
    if (x <= (uint32_t)INT32_MAX) return (int32_t)x;
    return -1 - (int32_t)(UINT32_MAX - x);
}

int main(void)
{
    static const int32_t edges[] = { INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX };
    uint32_t state = UINT32_C(0xa31f90d7);
    unsigned i, j, k;
    int32_t lo, hi;

    CHECK(!quantiva_range_expand_i32(0, 0, 0u, NULL, &hi));
    CHECK(!quantiva_range_expand_i32(0, 0, 0u, &lo, NULL));
    lo = 17;
    CHECK(!quantiva_range_expand_i32(0, 0, 0u, &lo, &lo) && lo == 17);
    for (i = 0u; i < sizeof(edges)/sizeof(edges[0]); ++i) {
        for (j = 0u; j < sizeof(edges)/sizeof(edges[0]); ++j) {
            for (k = 0u; k < 3u; ++k) {
                const int32_t lower = edges[i], upper = edges[j];
                const uint32_t amount = k == 0u ? 0u : (k == 1u ? 1u : UINT32_MAX);
                const int64_t expected_lower = (int64_t)lower - amount;
                const int64_t expected_upper = (int64_t)upper + amount;
                int32_t out_lower = 123, out_upper = -456;
                const int expected_ok = lower <= upper && expected_lower >= INT32_MIN && expected_upper <= INT32_MAX;
                const int actual_ok = quantiva_range_expand_i32(lower, upper, amount, &out_lower, &out_upper);
                CHECK(actual_ok == expected_ok);
                if (expected_ok) {
                    CHECK(out_lower == (int32_t)expected_lower && out_upper == (int32_t)expected_upper);
                } else {
                    CHECK(out_lower == 123 && out_upper == -456);
                }
            }
        }
    }
    for (i = 0u; i < 100000u; ++i) {
        const int32_t lower = as_i32(next_u32(&state));
        const int32_t upper = as_i32(next_u32(&state));
        const uint32_t amount = next_u32(&state);
        const int64_t expected_lower = (int64_t)lower - amount;
        const int64_t expected_upper = (int64_t)upper + amount;
        const int expected_ok = lower <= upper && expected_lower >= INT32_MIN && expected_upper <= INT32_MAX;
        int32_t out_lower = 123, out_upper = -456;
        const int actual_ok = quantiva_range_expand_i32(lower, upper, amount, &out_lower, &out_upper);
        CHECK(actual_ok == expected_ok);
        if (expected_ok) {
            CHECK(out_lower == (int32_t)expected_lower && out_upper == (int32_t)expected_upper);
        } else {
            CHECK(out_lower == 123 && out_upper == -456);
        }
    }
    return 0;
}

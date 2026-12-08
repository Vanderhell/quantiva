#include <quantiva/q_percent_to_ratio.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    int64_t out = INT64_C(77);
    int64_t value;
    for (value = -INT64_C(20000); value <= INT64_C(20000); ++value) {
        const uint64_t mag = value < 0
            ? (uint64_t)(-(value + INT64_C(1))) + UINT64_C(1)
            : (uint64_t)value;
        uint64_t q = mag / UINT64_C(100);
        const uint64_t r = mag % UINT64_C(100);
        int64_t expected;
        if (r > UINT64_C(50) ||
            (r == UINT64_C(50) && (q & UINT64_C(1)) != 0u)) {
            ++q;
        }
        expected = (int64_t)q;
        if (value < 0) expected = -expected;
        CHECK(quantiva_q_percent_to_ratio(value, &out) && out == expected);
    }
    CHECK(quantiva_q_percent_to_ratio(INT64_MIN, &out));
    CHECK(out == -INT64_C(92233720368547758));
    CHECK(quantiva_q_percent_to_ratio(INT64_MAX, &out));
    CHECK(out == INT64_C(92233720368547758));
    CHECK(!quantiva_q_percent_to_ratio(INT64_C(1), NULL));
    CHECK(out == INT64_C(92233720368547758));
    return 0;
}

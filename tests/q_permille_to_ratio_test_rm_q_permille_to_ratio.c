#include <quantiva/q_permille_to_ratio.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    int64_t out = INT64_C(77);
    int64_t raw;
    for (raw = -INT64_C(100000); raw <= INT64_C(100000); ++raw) {
        const uint64_t mag = raw < 0
            ? (uint64_t)(-(raw + INT64_C(1))) + UINT64_C(1)
            : (uint64_t)raw;
        uint64_t q = mag / UINT64_C(1000);
        const uint64_t r = mag % UINT64_C(1000);
        int64_t expected;
        if (r > UINT64_C(500) ||
            (r == UINT64_C(500) && (q & UINT64_C(1)) != 0u)) ++q;
        expected = (int64_t)q;
        if (raw < 0) expected = -expected;
        CHECK(quantiva_q_permille_to_ratio(raw, &out) && out == expected);
    }
    CHECK(quantiva_q_permille_to_ratio(INT64_MIN, &out));
    CHECK(out == -INT64_C(9223372036854776));
    CHECK(quantiva_q_permille_to_ratio(INT64_MAX, &out));
    CHECK(out == INT64_C(9223372036854776));
    CHECK(!quantiva_q_permille_to_ratio(INT64_C(1), NULL));
    CHECK(out == INT64_C(9223372036854776));
    return 0;
}

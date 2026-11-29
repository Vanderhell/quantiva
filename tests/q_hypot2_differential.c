#include <quantiva/q_hypot2.h>

#include <limits.h>
#include <stdint.h>
#include <stddef.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

/* Restoring square root oracle, structurally independent of production search. */
static uint64_t reference_hypot(int32_t x, int32_t y)
{
    uint64_t ax = x < 0 ? (uint64_t)(-(int64_t)x) : (uint64_t)x;
    uint64_t ay = y < 0 ? (uint64_t)(-(int64_t)y) : (uint64_t)y;
    uint64_t remainder = ax * ax + ay * ay;
    uint64_t root = 0u;
    uint64_t bit = UINT64_C(1) << 62u;

    while (bit > remainder) bit >>= 2u;
    while (bit != 0u) {
        if (remainder >= root + bit) {
            remainder -= root + bit;
            root = (root >> 1u) + bit;
        } else {
            root >>= 1u;
        }
        bit >>= 2u;
    }
    /* remainder is T-floor(sqrt(T))^2; half-way ties cannot occur for integer T. */
    if (remainder > root) ++root;
    return root;
}

static uint32_t next_u32(uint32_t *state)
{
    *state = *state * UINT32_C(1664525) + UINT32_C(1013904223);
    return *state;
}

int main(void)
{
    static const int32_t edges[][2] = {
        { 0, 0 }, { 1, 0 }, { 0, -1 }, { 3, 4 }, { -3, 4 },
        { INT32_MAX, 0 }, { INT32_MIN, 0 }, { 0, INT32_MIN },
        { INT32_MAX, INT32_MAX }, { INT32_MIN, INT32_MIN },
        { INT32_MIN, INT32_MAX }, { INT32_MAX, INT32_MIN }
    };
    uint32_t state = UINT32_C(0x243f6a88);
    unsigned i;

    for (i = 0u; i < (unsigned)(sizeof edges / sizeof edges[0]); ++i) {
        int32_t result = 123;
        uint64_t expected = reference_hypot(edges[i][0], edges[i][1]);
        bool ok = quantiva_q_hypot2(edges[i][0], edges[i][1], &result);
        CHECK(ok == (expected <= (uint64_t)INT32_MAX));
        if (ok) CHECK(result == (int32_t)expected);
        else CHECK(result == 123);
    }

    {
        int32_t result = 77;
        CHECK(!quantiva_q_hypot2(1, 2, NULL));
        CHECK(!quantiva_q_hypot2(INT32_MAX, INT32_MAX, &result));
        CHECK(result == 77);
    }

    for (i = 0u; i < 100000u; ++i) {
        /* Keep most generated vectors in the representable output range. */
        int32_t x = (int32_t)((int64_t)(next_u32(&state) % UINT32_C(3000000001)) - INT64_C(1500000000));
        int32_t y = (int32_t)((int64_t)(next_u32(&state) % UINT32_C(3000000001)) - INT64_C(1500000000));
        int32_t actual = INT32_C(0x13579bdf);
        uint64_t expected = reference_hypot(x, y);
        bool ok = quantiva_q_hypot2(x, y, &actual);
        CHECK(ok == (expected <= (uint64_t)INT32_MAX));
        if (ok) CHECK(actual == (int32_t)expected);
        else CHECK(actual == INT32_C(0x13579bdf));
    }

    return 0;
}

#include <quantiva/linear_interp_ratio_i32.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t rng_state = UINT32_C(0x861C1A4);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t signed_from_bits(uint32_t bits)
{
    return bits <= (uint32_t)INT32_MAX
        ? (int32_t)bits
        : (int32_t)((int64_t)bits - INT64_C(4294967296));
}

/* Exact weighted-sum reference; independent of the production delta method. */
static int32_t reference_interp(int32_t a, int32_t b,
                                uint32_t numerator, uint32_t denominator)
{
    int64_t weighted = (int64_t)a * (int64_t)(denominator - numerator)
                     + (int64_t)b * (int64_t)numerator;
    int64_t quotient = weighted / (int64_t)denominator;
    int64_t remainder = weighted % (int64_t)denominator;
    uint64_t magnitude = (uint64_t)(remainder < 0 ? -remainder : remainder);

    if (magnitude > (uint64_t)denominator - magnitude ||
        (magnitude == (uint64_t)denominator - magnitude && quotient % 2 != 0)) {
        quotient += weighted < 0 ? -1 : 1;
    }
    return (int32_t)quotient;
}

static int check_one(int32_t a, int32_t b, uint32_t numerator,
                     uint32_t denominator)
{
    int32_t result = INT32_C(0x13579BDF);
    int32_t expected = reference_interp(a, b, numerator, denominator);
    CHECK(quantiva_linear_interp_ratio_i32(a, b, numerator, denominator, &result));
    CHECK(result == expected);
    CHECK(result >= (a < b ? a : b) && result <= (a > b ? a : b));
    return 0;
}

int main(void)
{
    static const int32_t edges[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    static const uint32_t ratios[][2] = {
        {0u, 1u}, {1u, 1u}, {0u, UINT32_MAX},
        {1u, UINT32_MAX}, {UINT32_C(0x7fffffff), UINT32_MAX},
        {UINT32_C(0x80000000), UINT32_MAX},
        {UINT32_MAX - 1u, UINT32_MAX}, {UINT32_MAX, UINT32_MAX}
    };
    uint32_t i, j, k, denominator, numerator;
    int32_t a, b, result, reverse;

    for (i = 0u; i < (uint32_t)(sizeof edges / sizeof edges[0]); ++i) {
        for (j = 0u; j < (uint32_t)(sizeof edges / sizeof edges[0]); ++j) {
            for (k = 0u; k < (uint32_t)(sizeof ratios / sizeof ratios[0]); ++k) {
                CHECK(check_one(edges[i], edges[j], ratios[k][0], ratios[k][1]) == 0);
            }
        }
    }

    for (i = 0u; i < 100000u; ++i) {
        a = signed_from_bits(next_u32());
        b = signed_from_bits(next_u32());
        denominator = next_u32();
        if (denominator == 0u) denominator = UINT32_MAX;
        numerator = next_u32();
        if (numerator > denominator) numerator = denominator;
        CHECK(check_one(a, b, numerator, denominator) == 0);
        CHECK(quantiva_linear_interp_ratio_i32(b, a, denominator - numerator,
                                                denominator, &reverse));
        CHECK(reverse == reference_interp(a, b, numerator, denominator));
    }

    result = 77;
    CHECK(!quantiva_linear_interp_ratio_i32(0, 1, 0u, 0u, &result));
    CHECK(result == 77);
    CHECK(!quantiva_linear_interp_ratio_i32(0, 1, 2u, 1u, &result));
    CHECK(result == 77);
    CHECK(!quantiva_linear_interp_ratio_i32(0, 1, 0u, 1u, NULL));

    puts("linear_interp_ratio_i32: boundaries + 100000 exact-reference cases PASS");
    return 0;
}

#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include <quantiva/q_decimal_places.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint64_t state = UINT64_C(0x0D1CEB00C5EED123);
static uint32_t next_u32(void)
{
    uint32_t x = (uint32_t)state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    state = (state >> 32) ^ ((uint64_t)x << 32) ^ UINT64_C(0x9E3779B97F4A7C15);
    return x;
}

static uint32_t reference_ctz(uint64_t value)
{
    uint32_t count = 0u;
    if (value == 0u) return 64u;
    while ((value & UINT64_C(1)) == 0u) {
        ++count;
        value >>= 1;
    }
    return count;
}

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + UINT64_C(1)
                     : (uint64_t)value;
}

static unsigned reference_places(int64_t raw, unsigned fractional_bits)
{
    uint32_t trailing;
    if (raw == 0 || fractional_bits == 0u) return 0u;
    trailing = reference_ctz(magnitude_i64(raw));
    if (trailing > fractional_bits) trailing = fractional_bits;
    return fractional_bits - trailing;
}

int main(void)
{
    static const int64_t edges[] = {
        INT64_MIN, INT64_MIN + 1, -INT64_C(4611686018427387904),
        -INT64_C(8), -INT64_C(1), 0, 1, 8,
        INT64_C(4611686018427387904), INT64_MAX
    };
    unsigned i;
    int64_t raw;
    unsigned fractional_bits, actual;
    uint64_t magnitude;

    for (i = 0u; i < sizeof edges / sizeof edges[0]; ++i) {
        for (fractional_bits = 0u; fractional_bits <= 63u; ++fractional_bits) {
            actual = UINT_MAX;
            CHECK(quantiva_q_decimal_places(edges[i], fractional_bits, &actual));
            CHECK(actual == reference_places(edges[i], fractional_bits));
        }
    }

    for (i = 0u; i < 100000u; ++i) {
        magnitude = ((uint64_t)next_u32() << 31) ^ next_u32();
        magnitude &= (uint64_t)INT64_MAX;
        raw = (next_u32() & 1u) != 0u ? -(int64_t)magnitude : (int64_t)magnitude;
        if ((i & 1023u) == 0u) raw = INT64_MIN;
        fractional_bits = next_u32() & 63u;
        actual = UINT_MAX;
        CHECK(quantiva_q_decimal_places(raw, fractional_bits, &actual));
        CHECK(actual == reference_places(raw, fractional_bits));
    }

    actual = 77u;
    CHECK(!quantiva_q_decimal_places(1, 64u, &actual) && actual == 77u);
    CHECK(!quantiva_q_decimal_places(1, 16u, 0));
    puts("q_decimal_places: boundaries + 100000 seeded independent cases PASS");
    return 0;
}


#include <quantiva/q_ppm_to_ratio.h>
#include <quantiva/q_ratio_to_ppm.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            fprintf(stderr, "check failed at line %d\n", __LINE__); \
            return 1; \
        } \
    } while (0)

static uint64_t next_u64(uint64_t *state)
{
    uint64_t value = *state;
    value ^= value >> 12u;
    value ^= value << 25u;
    value ^= value >> 27u;
    *state = value;
    return value * UINT64_C(2685821657736338717);
}

static int64_t as_i64(uint64_t bits)
{
    if (bits <= (uint64_t)INT64_MAX) return (int64_t)bits;
    return -INT64_C(1) - (int64_t)(UINT64_MAX - bits);
}

static int32_t as_i32(uint32_t bits)
{
    if (bits <= (uint32_t)INT32_MAX) return (int32_t)bits;
    return -INT32_C(1) - (int32_t)(UINT32_MAX - bits);
}

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0
        ? (uint64_t)(-(value + INT64_C(1))) + UINT64_C(1)
        : (uint64_t)value;
}

static int64_t round_even_signed(int negative, uint64_t magnitude,
                                 uint64_t denominator)
{
    uint64_t quotient = magnitude / denominator;
    const uint64_t remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)))) {
        ++quotient;
    }
    return negative ? -(int64_t)quotient : (int64_t)quotient;
}

static int check_ppm_to_ratio(int64_t ppm, int64_t *output)
{
    const int64_t expected = round_even_signed(
        ppm < 0, magnitude_i64(ppm), UINT64_C(1000000));
    return quantiva_q_ppm_to_ratio(ppm, output) && *output == expected;
}

static int check_ratio_to_ppm(int32_t raw, unsigned fractional_bits,
                              int64_t *output)
{
    const int negative = raw < 0;
    const uint64_t raw_magnitude = raw < 0
        ? (uint64_t)(-(int64_t)raw)
        : (uint64_t)raw;
    const uint64_t scaled = raw_magnitude * UINT64_C(1000000);
    const int64_t expected = round_even_signed(
        negative, scaled, UINT64_C(1) << fractional_bits);
    return quantiva_q_ratio_to_ppm(raw, fractional_bits, output) &&
           *output == expected;
}

int main(void)
{
    static const int64_t ppm_edges[] = {
        INT64_MIN, INT64_MIN + INT64_C(1), -INT64_C(1500000),
        -INT64_C(500000), -1, 0, 1, INT64_C(500000),
        INT64_C(1500000), INT64_MAX - INT64_C(1), INT64_MAX
    };
    static const int32_t ratio_edges[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    uint64_t state = UINT64_C(0xD1B54A32D192ED03);
    int64_t output = INT64_C(1234567);
    size_t i;
    unsigned fractional_bits;
    uint32_t iteration;

    for (i = 0u; i < sizeof(ppm_edges) / sizeof(ppm_edges[0]); ++i) {
        CHECK(check_ppm_to_ratio(ppm_edges[i], &output));
    }
    CHECK(check_ppm_to_ratio(INT64_C(500000), &output) && output == 0);
    CHECK(check_ppm_to_ratio(INT64_C(1500000), &output) && output == 2);
    CHECK(check_ppm_to_ratio(-INT64_C(1500000), &output) && output == -2);
    CHECK(!quantiva_q_ppm_to_ratio(INT64_C(1000000), NULL));

    for (fractional_bits = 0u; fractional_bits <= 31u; ++fractional_bits) {
        for (i = 0u; i < sizeof(ratio_edges) / sizeof(ratio_edges[0]); ++i) {
            CHECK(check_ratio_to_ppm(ratio_edges[i], fractional_bits,
                                     &output));
        }
    }
    output = INT64_C(1234567);
    CHECK(!quantiva_q_ratio_to_ppm(1, 32u, &output));
    CHECK(output == INT64_C(1234567));
    CHECK(!quantiva_q_ratio_to_ppm(1, 16u, NULL));

    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        const int64_t ppm = as_i64(next_u64(&state));
        const int32_t raw = as_i32((uint32_t)next_u64(&state));
        const unsigned bits = (unsigned)(next_u64(&state) & UINT64_C(31));
        CHECK(check_ppm_to_ratio(ppm, &output));
        CHECK(check_ratio_to_ppm(raw, bits, &output));
    }

    puts("PASS ppm/ratio boundaries and 100000 deterministic cases per API");
    return 0;
}

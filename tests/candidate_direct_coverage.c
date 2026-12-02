#include <quantiva/centered_map.h>
#include <quantiva/dice_bits.h>
#include <quantiva/frugal.h>
#include <quantiva/jaccard_bits.h>
#include <quantiva/norm_linf.h>
#include <quantiva/overlap_bits.h>
#include <quantiva/p2.h>
#include <quantiva/q_headroom.h>
#include <quantiva/q_shift_sat.h>
#include <quantiva/root_shaper_q.h>
#include <quantiva/s_curve_map_q.h>
#include <quantiva/signed_unit_map.h>
#include <quantiva/softclip_q.h>
#include <quantiva/unit_map.h>

#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #expr); \
        return 1; \
    } \
} while (0)

static uint32_t rng_state = UINT32_C(0x71A5C3E9);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t as_i32(uint32_t value)
{
    if (value <= (uint32_t)INT32_MAX) return (int32_t)value;
    return (int32_t)(-1 - (int32_t)(UINT32_MAX - value));
}

static uint64_t round_even_positive(long double value)
{
    uint64_t q = (uint64_t)value;
    long double remainder = value - (long double)q;
    if ((remainder > 0.5L) || ((remainder == 0.5L) && ((q & 1u) != 0u))) ++q;
    return q;
}

static int64_t round_even_signed(long double value)
{
    if (value < 0.0L) return -(int64_t)round_even_positive(-value);
    return (int64_t)round_even_positive(value);
}

static unsigned popcount_ref(uint32_t value)
{
    unsigned count = 0u;
    while (value != 0u) {
        count += value & 1u;
        value >>= 1u;
    }
    return count;
}

static uint32_t ratio_q16_ref(uint32_t numerator, uint32_t denominator)
{
    uint64_t scaled = (uint64_t)numerator * UINT32_C(65536);
    uint64_t quotient = scaled / denominator;
    uint64_t remainder = scaled % denominator;
    if ((remainder > denominator - remainder) ||
        ((remainder == denominator - remainder) && ((quotient & 1u) != 0u))) ++quotient;
    return (uint32_t)quotient;
}

static int32_t q_shift_ref(int32_t value, unsigned shift)
{
    int64_t wide;
    if (value == 0) return 0;
    if (shift >= 31u) return value < 0 ? INT32_MIN : INT32_MAX;
    wide = (int64_t)value * (INT64_C(1) << shift);
    if (wide > INT32_MAX) return INT32_MAX;
    if (wide < INT32_MIN) return INT32_MIN;
    return (int32_t)wide;
}

static uint8_t headroom_ref(int32_t value)
{
    uint64_t magnitude = value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
    uint64_t limit = value < 0 ? UINT64_C(2147483648) : UINT64_C(2147483647);
    uint8_t count = 0u;
    while (count < 31u && magnitude <= (limit >> (count + 1u))) ++count;
    return count;
}

static int check_similarities(uint32_t a, uint32_t b, unsigned bits)
{
    uint32_t mask = bits == 32u ? UINT32_MAX : ((UINT32_C(1) << bits) - 1u);
    uint32_t aa = a & mask, bb = b & mask;
    uint32_t ca = popcount_ref(aa), cb = popcount_ref(bb);
    uint32_t inter = popcount_ref(aa & bb), uni = popcount_ref(aa | bb);
    uint32_t expected_j = uni == 0u ? UINT32_C(65536) : ratio_q16_ref(inter, uni);
    uint32_t denom_d = ca + cb;
    uint32_t expected_d = denom_d == 0u ? UINT32_C(65536) : ratio_q16_ref(2u * inter, denom_d);
    uint32_t denom_o = ca < cb ? ca : cb;
    uint32_t expected_o = denom_o == 0u ? (ca == 0u && cb == 0u ? UINT32_C(65536) : 0u)
                                               : ratio_q16_ref(inter, denom_o);
    uint32_t got = UINT32_C(0xA5A5A5A5);
    if (!quantiva_jaccard_bits_q(a, b, bits, &got) || got != expected_j) return 0;
    if (!quantiva_dice_bits_q(a, b, bits, &got) || got != expected_d) return 0;
    if (!quantiva_overlap_coefficient_bits_q(a, b, bits, &got) || got != expected_o) return 0;
    return 1;
}

static int check_maps(int32_t value, int32_t lo, int32_t hi, int32_t center, uint32_t radius)
{
    uint32_t unit = UINT32_C(0xA5A5A5A5);
    int32_t signed_unit = INT32_C(0x12345678), centered = INT32_C(0x12345678);
    uint32_t unit_expected;
    int64_t signed_expected, centered_expected;
    long double scaled;

    if (value <= lo) unit_expected = 0u;
    else if (value >= hi) unit_expected = UINT32_C(65536);
    else {
        scaled = ((long double)((int64_t)value - lo) * 65536.0L) /
                 (long double)((int64_t)hi - lo);
        unit_expected = (uint32_t)round_even_positive(scaled);
    }
    if (!quantiva_q_unit_interval_map(value, lo, hi, &unit) || unit != unit_expected) return 0;

    if (value <= lo) signed_expected = -32768;
    else if (value >= hi) signed_expected = 32768;
    else {
        scaled = (((long double)((int64_t)value - lo) * 2.0L -
                   (long double)((int64_t)hi - lo)) * 32768.0L) /
                 (long double)((int64_t)hi - lo);
        signed_expected = round_even_signed(scaled);
    }
    if (!quantiva_q_signed_unit_map(value, lo, hi, &signed_unit) ||
        signed_unit != (int32_t)signed_expected) return 0;

    {
        int64_t delta = (int64_t)value - center;
        if (delta >= (int64_t)radius) centered_expected = 32768;
        else if (delta <= -(int64_t)radius) centered_expected = -32768;
        else centered_expected = round_even_signed((long double)delta * 32768.0L / radius);
    }
    if (!quantiva_q_centered_map(value, center, radius, &centered) ||
        centered != (int32_t)centered_expected) return 0;
    return 1;
}

static int check_scalar_maps(uint32_t x)
{
    uint32_t got = UINT32_C(0xA5A5A5A5);
    uint32_t expected;
    int32_t soft = INT32_C(0x12345678);
    unsigned frac = 1u + (x % 30u);
    int32_t raw = as_i32(x);
    uint64_t scale = UINT64_C(1) << frac;
    uint64_t mag = raw < 0 ? (uint64_t)(-(int64_t)raw) : (uint64_t)raw;
    int64_t soft_expected = round_even_signed((long double)mag * scale / (scale + mag));
    uint32_t input = x % UINT32_C(65537);
    long double normalized = (long double)input / 65536.0L;
    uint32_t curve_expected = (uint32_t)round_even_positive(
        normalized * normalized * (3.0L - 2.0L * normalized) * 65536.0L);
    uint32_t root_expected = (uint32_t)round_even_positive(sqrtl((long double)input * 65536.0L));

    if (!quantiva_softclip_q(raw, frac, &soft) || soft != (int32_t)(raw < 0 ? -soft_expected : soft_expected)) return 0;
    if (!quantiva_s_curve_map_q16(input, &got) || got != curve_expected) return 0;
    if (!quantiva_root_shaper_q16(input, &got) || got != root_expected) return 0;
    expected = curve_expected;
    if (got != root_expected || expected > UINT32_C(65536)) return 0;
    return 1;
}

int main(void)
{
    static const int32_t edges[] = {INT32_MIN, INT32_MIN + 1, -32768, -1, 0, 1, 32767,
                                    INT32_MAX - 1, INT32_MAX};
    int32_t values[5] = {INT32_MIN, -1, 0, INT32_MAX, 42};
    uint32_t result = UINT32_C(0xA5A5A5A5);
    int32_t signed_result = INT32_C(0x12345678);
    uint32_t i;
    size_t j;
    quantiva_p2_quantile_i32_state p2 = {0};
    quantiva_frugal_quantile_i32_state frugal = {0};
    double estimate = -1.0;
    int32_t frugal_ref = 0;
    int32_t stream_min = -5, stream_max = 9;

    for (j = 0; j < sizeof(edges) / sizeof(edges[0]); ++j) {
        CHECK(quantiva_q_headroom_i32(edges[j]) == headroom_ref(edges[j]));
        for (i = 0; i <= 40u; ++i)
            CHECK(quantiva_q_shift_sat_i32(edges[j], i) == q_shift_ref(edges[j], i));
    }
    CHECK(quantiva_q_headroom_i32(0) == 31u);
    CHECK(quantiva_q_norm_linf_i32(values, 5u, &result));
    CHECK(result == UINT32_C(2147483648));
    result = UINT32_C(0xA5A5A5A5);
    CHECK(!quantiva_q_norm_linf_i32(NULL, 5u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_q_norm_linf_i32(values, 0u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_q_norm_linf_i32(values, 5u, NULL));

    CHECK(!quantiva_q_unit_interval_map(0, 1, 1, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_q_signed_unit_map(0, 2, 1, &signed_result));
    CHECK(signed_result == INT32_C(0x12345678));
    CHECK(!quantiva_q_centered_map(0, 0, 0u, &signed_result));
    CHECK(signed_result == INT32_C(0x12345678));
    CHECK(!quantiva_softclip_q(1, 0u, &signed_result));
    CHECK(signed_result == INT32_C(0x12345678));
    CHECK(!quantiva_softclip_q(1, 31u, &signed_result));
    CHECK(signed_result == INT32_C(0x12345678));
    CHECK(!quantiva_s_curve_map_q16(65537u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_root_shaper_q16(65537u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_jaccard_bits_q(1u, 1u, 0u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_dice_bits_q(1u, 1u, 33u, &result) && result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_overlap_coefficient_bits_q(1u, 1u, 0u, &result) && result == UINT32_C(0xA5A5A5A5));

    CHECK(quantiva_p2_quantile_i32_init(&p2, 32768u));
    CHECK(!quantiva_p2_quantile_i32_estimate(&p2, &estimate) && estimate == -1.0);
    CHECK(quantiva_p2_quantile_i32_step(&p2, 9));
    CHECK(quantiva_p2_quantile_i32_step(&p2, -5));
    CHECK(quantiva_p2_quantile_i32_step(&p2, 7));
    CHECK(quantiva_p2_quantile_i32_step(&p2, 3));
    CHECK(quantiva_p2_quantile_i32_step(&p2, 1));
    CHECK(quantiva_p2_quantile_i32_estimate(&p2, &estimate) && estimate == 3.0);
    CHECK(!quantiva_p2_quantile_i32_init(&p2, 0u));
    CHECK(quantiva_frugal_quantile_i32_init(&frugal, UINT16_C(32768)));
    CHECK(quantiva_frugal_quantile_i32_step(&frugal, 10, 0u));
    frugal_ref = 10;

    for (i = 0; i < UINT32_C(100000); ++i) {
        uint32_t a = next_u32(), b = next_u32();
        unsigned bits = 1u + (next_u32() % 32u);
        int32_t x = as_i32(next_u32());
        int32_t lo = as_i32(next_u32()), hi = as_i32(next_u32());
        int32_t center = as_i32(next_u32());
        uint32_t radius = 1u + (next_u32() & UINT32_C(0x7FFFFFFF));
        uint32_t qx = next_u32() % UINT32_C(65537);
        int32_t sample = as_i32(next_u32());
        uint16_t random_q16 = (uint16_t)next_u32();
        CHECK(quantiva_q_shift_sat_i32(x, bits) == q_shift_ref(x, bits));
        CHECK(quantiva_q_headroom_i32(x) == headroom_ref(x));
        if (lo > hi) { int32_t t = lo; lo = hi; hi = t; }
        if (lo == hi) { if (hi < INT32_MAX) ++hi; else --lo; }
        CHECK(check_maps(x, lo, hi, center, radius));
        CHECK(check_scalar_maps(qx));
        CHECK(check_similarities(a, b, bits));

        if (!frugal.initialized) frugal_ref = sample;
        else if ((sample > frugal_ref) && ((uint32_t)random_q16 >= 32768u)) ++frugal_ref;
        else if ((sample < frugal_ref) && ((uint32_t)random_q16 >= 32768u)) --frugal_ref;
        CHECK(quantiva_frugal_quantile_i32_step(&frugal, sample, random_q16));
        CHECK(frugal.estimate == frugal_ref);

        if (sample < stream_min) stream_min = sample;
        if (sample > stream_max) stream_max = sample;
        CHECK(quantiva_p2_quantile_i32_step(&p2, sample));
        CHECK(quantiva_p2_quantile_i32_estimate(&p2, &estimate));
        CHECK(estimate >= (double)stream_min && estimate <= (double)stream_max);
    }

    puts("PASS 100,000 seeded direct-operation cases plus state and boundary checks");
    return 0;
}

#include <quantiva/approx_convexity_check_q.h>
#include <quantiva/approx_max_error_q.h>
#include <quantiva/approx_merge_error_q.h>
#include <quantiva/approx_relative_error_q.h>
#include <quantiva/approx_rms_error_q.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { \
    (void)fprintf(stderr, "check failed at %s:%d: %s\n", __FILE__, __LINE__, #c); \
    return 1; \
} } while (0)

static uint32_t rng_state = UINT32_C(0x8A31D72B);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t next_i32(void)
{
    return (int32_t)((int64_t)next_u32() - INT64_C(2147483648));
}

static int16_t next_i16(void)
{
    return (int16_t)((int32_t)(next_u32() & UINT32_C(0xFFFF)) - INT32_C(32768));
}

static uint64_t magnitude_i64(int64_t value)
{
    return (uint64_t)(value < 0 ? -value : value);
}

static int test_max_and_relative(void)
{
    uint32_t iteration;
    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        int32_t reference[8], approximation[8];
        size_t count = (size_t)(next_u32() % 8u) + 1u, i;
        uint32_t expected_max = 0u, got_max = UINT32_C(0xDEADBEEF);
        long double expected_relative = -1.0L;
        quantiva_approx_relative_error_q_result got_relative = { 0u, 0u };

        for (i = 0u; i < count; ++i) {
            int64_t difference;
            uint64_t error;
            reference[i] = next_i32();
            if (reference[i] == 0) reference[i] = 1;
            approximation[i] = next_i32();
            difference = (int64_t)reference[i] - (int64_t)approximation[i];
            error = magnitude_i64(difference);
            if (error > expected_max) expected_max = (uint32_t)error;
            if (reference[i] != 0) {
                long double ratio = fabsl((long double)approximation[i] - reference[i]) /
                                    fabsl((long double)reference[i]);
                if (ratio > expected_relative) expected_relative = ratio;
            }
        }
        CHECK(quantiva_approx_max_error_q(reference, approximation, count, &got_max));
        CHECK(got_max == expected_max);
        if (expected_relative >= 0.0L) {
            long double actual;
            CHECK(quantiva_approx_relative_error_q(reference, approximation, count,
                                                    &got_relative));
            actual = (long double)got_relative.numerator / got_relative.denominator;
            CHECK(fabsl(actual - expected_relative) <
                  1.0e-12L * (1.0L + expected_relative));
        } else {
            quantiva_approx_relative_error_q_result sentinel = { 123u, 456u };
            CHECK(!quantiva_approx_relative_error_q(reference, approximation, count,
                                                     &sentinel));
            CHECK(sentinel.numerator == 123u && sentinel.denominator == 456u);
        }
    }
    return 0;
}

static int test_convexity(void)
{
    uint32_t iteration;
    const int32_t one_value = 0;
    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        int32_t values[16];
        size_t count = (size_t)(next_u32() % 16u), i;
        int expected = 1;
        int64_t previous = 0;
        for (i = 0u; i < count; ++i) values[i] = next_i32();
        if (count >= 3u) {
            previous = (int64_t)values[1] - values[0];
            for (i = 2u; i < count; ++i) {
                int64_t current = (int64_t)values[i] - values[i - 1u];
                if (current < previous) expected = 0;
                previous = current;
            }
        }
        CHECK(quantiva_approx_convexity_check_q(count == 0u ? NULL : values, count) ==
              (expected != 0));
    }
    CHECK(!quantiva_approx_convexity_check_q(NULL, 1u));
    CHECK(!quantiva_approx_convexity_check_q(&one_value, 65537u));
    return 0;
}

static int test_merge_error(void)
{
    uint32_t iteration;
    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        uint16_t x[10];
        int32_t y[10];
        size_t count = (size_t)(next_u32() % 9u) + 2u, i;
        uint32_t span;
        long double max_scaled_error = 0.0L;
        quantiva_approx_merge_error_q_result result = { UINT64_MAX, 0u };
        x[0] = (uint16_t)(next_u32() & UINT32_C(0xFFFF));
        for (i = 0u; i < count; ++i) {
            if (i != 0u) {
                uint32_t step = (next_u32() % 257u) + 1u;
                if ((uint32_t)x[i - 1u] + step > UINT16_MAX) {
                    step = 1u;
                    x[0] = 0u;
                    for (size_t j = 1u; j < i; ++j) x[j] = (uint16_t)(x[j - 1u] + 1u);
                }
                x[i] = (uint16_t)(x[i - 1u] + step);
            }
            y[i] = next_i32();
        }
        span = (uint32_t)x[count - 1u] - (uint32_t)x[0];
        for (i = 1u; i + 1u < count; ++i) {
            long double left = (long double)((uint32_t)x[i] - (uint32_t)x[0]);
            long double chord = (long double)y[0] +
                ((long double)y[count - 1u] - y[0]) * left / span;
            long double scaled = fabsl(((long double)y[i] - chord) * span);
            if (scaled > max_scaled_error) max_scaled_error = scaled;
        }
        CHECK(quantiva_approx_merge_error_q(x, y, count, &result));
        CHECK(result.denominator == span);
        CHECK(fabsl((long double)result.numerator - max_scaled_error) < 0.25L);
    }
    return 0;
}

static int test_rms_error(void)
{
    uint32_t iteration;
    for (iteration = 0u; iteration < UINT32_C(100000); ++iteration) {
        int16_t reference[32], approximation[32];
        size_t count = (size_t)(next_u32() % 32u) + 1u, i;
        uint64_t sum = 0u;
        long double rms;
        uint32_t expected, actual = UINT32_C(0xDEADBEEF);
        for (i = 0u; i < count; ++i) {
            int32_t d;
            reference[i] = next_i16();
            approximation[i] = next_i16();
            d = (int32_t)reference[i] - approximation[i];
            sum += (uint64_t)((int64_t)d * d);
        }
        rms = sqrtl((long double)sum / count);
        expected = (uint32_t)floorl(rms);
        if (rms - expected > 0.5L) ++expected;
        else if (rms - expected == 0.5L && (expected & 1u) != 0u) ++expected;
        CHECK(quantiva_approx_rms_error_q(reference, approximation, count, &actual));
        CHECK(actual == expected);
    }
    return 0;
}

static int test_boundaries_and_failures(void)
{
    const int32_t low[] = { INT32_MIN };
    const int32_t high[] = { INT32_MAX };
    const int32_t convex_extreme[] = { INT32_MIN, INT32_MAX };
    const int32_t zero_reference[] = { 0 };
    const int16_t rms_low[] = { INT16_MIN };
    const int16_t rms_high[] = { INT16_MAX };
    const uint16_t x[] = { 7u, 19u };
    const int32_t y[] = { INT32_MIN, INT32_MAX };
    uint32_t max_error = 123u, rms_error = 456u;
    quantiva_approx_relative_error_q_result relative = { 11u, 13u };
    quantiva_approx_merge_error_q_result merge = { 17u, 19u };

    CHECK(quantiva_approx_max_error_q(low, high, 1u, &max_error));
    CHECK(max_error == UINT32_MAX);
    CHECK(quantiva_approx_convexity_check_q(convex_extreme, 2u));
    CHECK(quantiva_approx_rms_error_q(rms_low, rms_high, 1u, &rms_error));
    CHECK(rms_error == UINT32_C(65535));
    CHECK(quantiva_approx_merge_error_q(x, y, 2u, &merge));
    CHECK(merge.numerator == 0u && merge.denominator == 12u);
    CHECK(!quantiva_approx_relative_error_q(zero_reference, high, 1u, &relative));
    CHECK(relative.numerator == 11u && relative.denominator == 13u);
    max_error = 123u;
    CHECK(!quantiva_approx_max_error_q(low, high, 0u, &max_error));
    CHECK(max_error == 123u);
    rms_error = 456u;
    CHECK(!quantiva_approx_rms_error_q(NULL, rms_high, 1u, &rms_error));
    CHECK(rms_error == 456u);
    return 0;
}

int main(void)
{
    CHECK(test_max_and_relative() == 0);
    CHECK(test_convexity() == 0);
    CHECK(test_merge_error() == 0);
    CHECK(test_rms_error() == 0);
    CHECK(test_boundaries_and_failures() == 0);
    (void)puts("PASS 100,000 deterministic cases per approximation metric");
    return 0;
}

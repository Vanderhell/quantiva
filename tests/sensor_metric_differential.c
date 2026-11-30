#include <quantiva/cap_from_charge_time_q.h>
#include <quantiva/cap_proximity_score_q.h>
#include <quantiva/compress_savings_q.h>
#include <quantiva/constant_accel_predict_q.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { \
    (void)fprintf(stderr, "check failed at %s:%d: %s\n", __FILE__, __LINE__, #c); \
    return 1; \
} } while (0)

static uint32_t rng_state = UINT32_C(0x5E1150A7);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t next_i32_small(void)
{
    return (int32_t)(next_u32() % UINT32_C(200001)) - INT32_C(100000);
}

static int64_t round_even_ld(long double value)
{
    const int negative = value < 0.0L;
    const long double magnitude = negative ? -value : value;
    const long double floor_value = floorl(magnitude);
    int64_t result = (int64_t)floor_value;
    const long double fraction = magnitude - floor_value;
    if (fraction > 0.5L || (fraction == 0.5L && (result & INT64_C(1)) != 0)) {
        ++result;
    }
    return negative ? -result : result;
}

static int test_capacitance(void)
{
    uint32_t i;
    for (i = 0u; i < UINT32_C(100000); ++i) {
        uint32_t current = next_u32() % UINT32_C(1000001);
        uint32_t elapsed = next_u32() % UINT32_C(1000001);
        uint32_t delta = (next_u32() % UINT32_C(1000000)) + 1u;
        uint64_t expected = (uint64_t)round_even_ld(
            (long double)current * elapsed / delta);
        uint64_t actual = UINT64_C(0xA5A5A5A5);
        CHECK(quantiva_cap_from_charge_time_q(current, elapsed, delta, &actual));
        CHECK(actual == expected);
    }
    {
        uint64_t actual = 99u;
        const uint64_t product = (uint64_t)UINT32_MAX * UINT32_MAX;
        CHECK(quantiva_cap_from_charge_time_q(UINT32_MAX, UINT32_MAX, 1u, &actual));
        CHECK(actual == product);
        CHECK(quantiva_cap_from_charge_time_q(1u, 1u, 2u, &actual) && actual == 0u);
        CHECK(quantiva_cap_from_charge_time_q(3u, 1u, 2u, &actual) && actual == 2u);
        actual = 99u;
        CHECK(!quantiva_cap_from_charge_time_q(UINT32_MAX, 12u, 0u, &actual));
        CHECK(actual == 99u);
    }
    return 0;
}

static int test_proximity_score(void)
{
    uint32_t i;
    for (i = 0u; i < UINT32_C(100000); ++i) {
        int32_t detect = next_i32_small();
        int32_t span = (int32_t)(next_u32() % UINT32_C(200000)) + 1;
        int32_t full = detect + span;
        int32_t touch = next_i32_small();
        uint32_t expected;
        uint32_t actual = UINT32_C(0xDEADBEEF);
        if (touch <= detect) expected = 0u;
        else if (touch >= full) expected = UINT32_C(65536);
        else expected = (uint32_t)round_even_ld(
            ((long double)touch - detect) * 65536.0L / span);
        CHECK(quantiva_cap_proximity_score_q(touch, detect, full, &actual));
        CHECK(actual == expected);
    }
    {
        uint32_t actual = 123u;
        CHECK(quantiva_cap_proximity_score_q(0, INT32_MIN, INT32_MAX, &actual));
        CHECK(actual == 32768u);
        CHECK(quantiva_cap_proximity_score_q(1, 0, 131072, &actual) && actual == 0u);
        CHECK(quantiva_cap_proximity_score_q(3, 0, 131072, &actual) && actual == 2u);
        actual = 32768u;
        CHECK(!quantiva_cap_proximity_score_q(4, 7, 7, &actual));
        CHECK(actual == 32768u);
    }
    return 0;
}

static int test_compression_savings(void)
{
    uint32_t i;
    for (i = 0u; i < UINT32_C(100000); ++i) {
        uint32_t original = (next_u32() % UINT32_C(1000000)) + 1u;
        uint32_t compressed = next_u32() % UINT32_C(2000001);
        int64_t expected = round_even_ld(
            ((long double)original - compressed) * 65536.0L / original);
        int32_t actual = INT32_C(0x12345678);
        const int representable = expected >= INT32_MIN && expected <= INT32_MAX;
        const int ok = quantiva_compress_savings_q(original, compressed, &actual);
        CHECK(ok == representable);
        if (representable) CHECK(actual == (int32_t)expected);
        else CHECK(actual == INT32_C(0x12345678));
    }
    {
        int32_t actual = 321;
        CHECK(quantiva_compress_savings_q(UINT32_MAX, 0u, &actual));
        CHECK(actual == 65536);
        CHECK(quantiva_compress_savings_q(131072u, 131071u, &actual) && actual == 0);
        CHECK(quantiva_compress_savings_q(131072u, 131067u, &actual) && actual == 2);
        CHECK(quantiva_compress_savings_q(131072u, 131073u, &actual) && actual == 0);
        actual = 321;
        CHECK(!quantiva_compress_savings_q(1u, UINT32_MAX, &actual));
        CHECK(actual == 321);
        CHECK(!quantiva_compress_savings_q(0u, 0u, &actual) && actual == 321);
    }
    return 0;
}

static int test_constant_acceleration(void)
{
    uint32_t i;
    for (i = 0u; i < UINT32_C(100000); ++i) {
        int32_t position = next_i32_small();
        int32_t velocity = next_i32_small();
        int32_t acceleration = next_i32_small();
        uint32_t dt = next_u32() % UINT32_C(65536);
        const int64_t expected = (int64_t)position +
            round_even_ld((long double)velocity * dt / 1000000.0L) +
            round_even_ld((long double)acceleration * dt * dt / 2000000000000.0L);
        int32_t actual = INT32_C(0x12345678);
        CHECK(quantiva_constant_accel_predict_q(position, velocity, acceleration,
                                                dt, &actual));
        CHECK(actual == expected);
    }
    {
        int32_t actual = 777;
        CHECK(quantiva_constant_accel_predict_q(INT32_MIN, INT32_MAX, INT32_MIN,
                                                0u, &actual));
        CHECK(actual == INT32_MIN);
        CHECK(quantiva_constant_accel_predict_q(0, 500000, 0, 1u, &actual));
        CHECK(actual == 0);
        CHECK(quantiva_constant_accel_predict_q(0, 1500000, 0, 1u, &actual));
        CHECK(actual == 2);
        CHECK(quantiva_constant_accel_predict_q(0, -1500000, 0, 1u, &actual));
        CHECK(actual == -2);
        actual = 777;
        CHECK(!quantiva_constant_accel_predict_q(0, 0, 0, 65536u, &actual));
        CHECK(actual == 777);
        CHECK(!quantiva_constant_accel_predict_q(0, 0, 0, 1u, NULL));
    }
    return 0;
}

int main(void)
{
    CHECK(test_capacitance() == 0);
    CHECK(test_proximity_score() == 0);
    CHECK(test_compression_savings() == 0);
    CHECK(test_constant_acceleration() == 0);
    (void)puts("PASS 100,000 deterministic cases per sensor metric");
    return 0;
}

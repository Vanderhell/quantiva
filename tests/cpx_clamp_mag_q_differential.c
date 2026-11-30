#include <quantiva/cpx_clamp_mag_q.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(c) do { if (!(c)) { \
    (void)fprintf(stderr, "check failed at %s:%d: %s\n", __FILE__, __LINE__, #c); \
    return 1; \
} } while (0)

static uint32_t rng_state = UINT32_C(0xC1A0BEEF);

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

static uint64_t ceil_root_reference(uint64_t value)
{
    uint64_t root = (uint64_t)ceill(sqrtl((long double)value));
    while (root != 0u && (root - 1u) * (root - 1u) >= value) --root;
    while (root * root < value) ++root;
    return root;
}

static uint64_t magnitude(int32_t value)
{
    return value < 0 ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
}

static int32_t signed_component(uint64_t value, int negative)
{
    if (negative == 0) return (int32_t)value;
    if (value == UINT64_C(2147483648)) return INT32_MIN;
    return -(int32_t)value;
}

static quantiva_cpx_q reference(quantiva_cpx_q input, uint32_t maximum)
{
    const uint64_t real = magnitude(input.real);
    const uint64_t imag = magnitude(input.imag);
    const uint64_t squared = real * real + imag * imag;
    const uint64_t limit_squared = (uint64_t)maximum * maximum;
    quantiva_cpx_q result;
    if (squared <= limit_squared) return input;
    {
        const uint64_t denominator = ceil_root_reference(squared);
        const uint64_t scaled_real = real * maximum / denominator;
        const uint64_t scaled_imag = imag * maximum / denominator;
        result.real = signed_component(scaled_real, input.real < 0);
        result.imag = signed_component(scaled_imag, input.imag < 0);
    }
    return result;
}

static int check(quantiva_cpx_q input, uint32_t maximum)
{
    const quantiva_cpx_q expected = reference(input, maximum);
    quantiva_cpx_q actual = { INT32_C(0x12345678), -INT32_C(0x1234567) };
    if (!quantiva_cpx_clamp_mag_q(&input, maximum, &actual)) return 0;
    if (actual.real != expected.real || actual.imag != expected.imag) return 0;
    {
        quantiva_cpx_q inplace = input;
        if (!quantiva_cpx_clamp_mag_q(&inplace, maximum, &inplace)) return 0;
        if (inplace.real != expected.real || inplace.imag != expected.imag) return 0;
    }
    return 1;
}

int main(void)
{
    uint32_t i;
    static const quantiva_cpx_q boundary[] = {
        { 0, 0 }, { INT32_MIN, 0 }, { 0, INT32_MIN },
        { INT32_MAX, INT32_MAX }, { INT32_MIN, INT32_MIN },
        { INT32_MIN, INT32_MAX }, { INT32_MAX, INT32_MIN },
        { 3, 4 }, { -3, 4 }, { 3, -4 }, { -3, -4 }
    };
    static const uint32_t limits[] = {
        0u, 1u, 3u, 4u, 5u, UINT32_C(2147483647),
        UINT32_C(2147483648), UINT32_MAX
    };
    const quantiva_cpx_q some = { 1, 2 };
    quantiva_cpx_q unchanged = { 17, -19 };
    size_t a, b;
    for (a = 0u; a < sizeof(boundary) / sizeof(boundary[0]); ++a) {
        for (b = 0u; b < sizeof(limits) / sizeof(limits[0]); ++b) {
            CHECK(check(boundary[a], limits[b]));
        }
    }
    for (i = 0u; i < UINT32_C(100000); ++i) {
        const quantiva_cpx_q input = { next_i32(), next_i32() };
        CHECK(check(input, next_u32()));
    }
    CHECK(!quantiva_cpx_clamp_mag_q(NULL, 1u, &unchanged));
    CHECK(unchanged.real == 17 && unchanged.imag == -19);
    CHECK(!quantiva_cpx_clamp_mag_q(&some, 1u, NULL));
    (void)puts("PASS 100,000 deterministic complex magnitude clamp cases");
    return 0;
}

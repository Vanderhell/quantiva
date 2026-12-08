#include <quantiva/bit_autocorr1_q.h>
#include <quantiva/bit_autocorr2_q.h>

#include <stdint.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t random_state = UINT32_C(0x2218ac01);

static uint32_t next_u32(void)
{
    random_state ^= random_state << 13u;
    random_state ^= random_state >> 17u;
    random_state ^= random_state << 5u;
    return random_state;
}

/* Independent reference from the centered-sample covariance definition.
 * It does not use packed population/pair-count identities from production. */
static int reference_q16(uint32_t word, uint32_t lag, int32_t *result)
{
    int64_t centered[32];
    int64_t sum = 0, covariance = 0, energy = 0;
    int64_t scaled, quotient, remainder;
    uint64_t rem_mag;
    uint32_t i;
    for (i = 0u; i < 32u; ++i)
        sum += (int64_t)((word >> i) & UINT32_C(1));
    if (sum == 0 || sum == 32) return 0;
    for (i = 0u; i < 32u; ++i) {
        centered[i] = INT64_C(32) * (int64_t)((word >> i) & UINT32_C(1)) - sum;
        energy += centered[i] * centered[i];
    }
    for (i = 0u; i + lag < 32u; ++i)
        covariance += centered[i] * centered[i + lag];
    scaled = covariance * INT64_C(65536);
    quotient = scaled / energy;
    remainder = scaled % energy;
    rem_mag = remainder < 0 ? (uint64_t)(-remainder) : (uint64_t)remainder;
    if (rem_mag * UINT64_C(2) > (uint64_t)energy ||
        (rem_mag * UINT64_C(2) == (uint64_t)energy && quotient % 2 != 0))
        quotient += scaled < 0 ? -1 : 1;
    *result = (int32_t)quotient;
    return 1;
}

static int check_word(uint32_t word)
{
    int32_t expected1 = INT32_C(1234567), expected2 = INT32_C(1234567);
    int32_t actual1 = INT32_C(1234567), actual2 = INT32_C(1234567);
    int valid1 = reference_q16(word, 1u, &expected1);
    int valid2 = reference_q16(word, 2u, &expected2);
    int actual_valid1 = quantiva_bit_autocorr1_q(word, &actual1);
    int actual_valid2 = quantiva_bit_autocorr2_q(word, &actual2);
    CHECK(actual_valid1 == valid1 && actual_valid2 == valid2);
    CHECK(actual1 == expected1 && actual2 == expected2);
    return 0;
}

int main(void)
{
    uint32_t word, i;
    int32_t output = INT32_C(0x12345678);
    for (word = 0u; word <= UINT32_C(65535); ++word)
        CHECK(check_word(word) == 0);
    for (i = 0u; i < UINT32_C(100000); ++i)
        CHECK(check_word(next_u32()) == 0);
    CHECK(check_word(UINT32_C(0xaaaaaaaa)) == 0);
    CHECK(check_word(UINT32_C(0x55555555)) == 0);
    CHECK(check_word(UINT32_C(0x7fffffff)) == 0);
    CHECK(check_word(UINT32_C(0xcccccccc)) == 0);

    CHECK(!quantiva_bit_autocorr1_q(UINT32_C(0), &output));
    CHECK(output == INT32_C(0x12345678));
    CHECK(!quantiva_bit_autocorr1_q(UINT32_MAX, &output));
    CHECK(output == INT32_C(0x12345678));
    CHECK(!quantiva_bit_autocorr1_q(UINT32_C(1), 0));
    CHECK(!quantiva_bit_autocorr2_q(UINT32_C(0), &output));
    CHECK(output == INT32_C(0x12345678));
    CHECK(!quantiva_bit_autocorr2_q(UINT32_MAX, &output));
    CHECK(output == INT32_C(0x12345678));
    CHECK(!quantiva_bit_autocorr2_q(UINT32_C(1), 0));
    return 0;
}

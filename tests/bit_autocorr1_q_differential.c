#include <stddef.h>
#include <quantiva/bit_autocorr1_q.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t random_state = UINT32_C(0x2218AC01);

static uint32_t next_u32(void)
{
    random_state ^= random_state << 13u;
    random_state ^= random_state >> 17u;
    random_state ^= random_state << 5u;
    return random_state;
}

/* Independent direct centered-sample calculation with integer-scaled terms. */
static int reference_q16(uint32_t word, int32_t *result)
{
    int64_t centered[32];
    int64_t sum = 0;
    int64_t covariance = 0;
    int64_t energy = 0;
    int64_t scaled;
    int64_t quotient;
    int64_t remainder;
    uint64_t remainder_magnitude;
    uint32_t i;

    for (i = 0u; i < 32u; ++i) {
        sum += (int64_t)((word >> i) & UINT32_C(1));
    }
    if (sum == 0 || sum == 32) {
        return 0;
    }
    for (i = 0u; i < 32u; ++i) {
        centered[i] = INT64_C(32) *
            (int64_t)((word >> i) & UINT32_C(1)) - sum;
        energy += centered[i] * centered[i];
    }
    for (i = 0u; i < 31u; ++i) {
        covariance += centered[i] * centered[i + 1u];
    }

    scaled = covariance * INT64_C(65536);
    quotient = scaled / energy;
    remainder = scaled % energy;
    remainder_magnitude = remainder < 0 ?
        (uint64_t)(-remainder) : (uint64_t)remainder;
    if (remainder_magnitude * UINT64_C(2) > (uint64_t)energy ||
        (remainder_magnitude * UINT64_C(2) == (uint64_t)energy &&
         quotient % INT64_C(2) != 0)) {
        quotient += scaled < 0 ? -1 : 1;
    }
    *result = (int32_t)quotient;
    return 1;
}

static int check(uint32_t word)
{
    int32_t actual = INT32_C(1234567);
    int32_t expected = INT32_C(1234567);
    const int has_expected = reference_q16(word, &expected);
    const int has_actual = quantiva_bit_autocorr1_q(word, &actual);
    if (has_actual != has_expected) {
        return 0;
    }
    if (has_expected != 0) {
        return actual == expected;
    }
    return actual == INT32_C(1234567);
}

int main(void)
{
    uint32_t word;
    uint32_t i;

    for (word = 0u; word <= UINT32_C(65535); ++word) {
        if (!check(word)) {
            return 1;
        }
    }
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        if (!check(next_u32())) {
            return 2;
        }
    }
    if (!check(UINT32_C(0xAAAAAAAA)) || !check(UINT32_C(0x55555555)) ||
        !check(UINT32_C(0x7FFFFFFF)) || !check(UINT32_C(1))) {
        return 3;
    }
    if (quantiva_bit_autocorr1_q(UINT32_C(0x12345678), NULL)) {
        return 4;
    }
    puts("PASS 1,065,540 centered autocorrelation comparisons plus null-output rejection");
    return 0;
}

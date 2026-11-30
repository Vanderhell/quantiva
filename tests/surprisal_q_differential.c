#include <quantiva/surprisal_q.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

int main(void)
{
    uint32_t previous = UINT32_MAX;
    uint32_t probability;

    for (probability = 1u; probability <= UINT32_C(65536); ++probability) {
        uint32_t actual = UINT32_MAX;
        uint32_t wrapper = UINT32_MAX;
        long double exact = -logl((long double)probability / 65536.0L) / logl(2.0L);
        uint32_t expected = (uint32_t)floorl(exact * 65536.0L + 0.5L);
        uint32_t error;

        CHECK(quantiva_surprisal_q_experiment(probability, &actual));
        CHECK(quantiva_surprisal_q(probability, &wrapper));
        CHECK(wrapper == actual);
        error = actual > expected ? actual - expected : expected - actual;
        CHECK(error <= 1u);
        CHECK(actual <= previous);
        previous = actual;
    }
    CHECK(previous == 0u);

    {
        uint32_t output = UINT32_C(0x13579bdf);
        CHECK(!quantiva_surprisal_q_experiment(0u, &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!quantiva_surprisal_q_experiment(UINT32_C(65537), &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!quantiva_surprisal_q_experiment(UINT32_MAX, &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!quantiva_surprisal_q_experiment(1u, NULL));
        CHECK(!quantiva_surprisal_q(0u, &output));
        CHECK(output == UINT32_C(0x13579bdf));
        CHECK(!quantiva_surprisal_q(1u, NULL));
    }

    puts("surprisal_q: exhaustive valid Q16.16 probabilities, wrapper parity, monotonicity and invalid output preservation PASS");
    return 0;
}

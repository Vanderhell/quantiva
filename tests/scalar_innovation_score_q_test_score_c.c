#include "quantiva/scalar_innovation_score_q.h"
#include <limits.h>
#include <stddef.h>
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void)
{
    uint64_t score = 99u;
    CHECK(quantiva_scalar_innovation_score_q(0, 2, 3, 1, &score) && score == 1u);
    CHECK(quantiva_scalar_innovation_score_q(0, 1, 1, 1, &score) && score == 0u);
    CHECK(quantiva_scalar_innovation_score_q(0, 3, 3, 3, &score) && score == 2u);
    CHECK(quantiva_scalar_innovation_score_q(0, -3, 3, 3, &score) && score == 2u);
    CHECK(quantiva_scalar_innovation_score_q(0, 3, 3, 4, &score) && score == 1u);
    CHECK(quantiva_scalar_innovation_score_q(INT32_MIN, INT32_MAX, 0, 1, &score) &&
          score == UINT64_C(18446744065119617025));
    score = 123u;
    CHECK(!quantiva_scalar_innovation_score_q(0, 0, 0, 0, &score) && score == 123u);
    CHECK(!quantiva_scalar_innovation_score_q(0, 0, -1, 1, &score) && score == 123u);
    CHECK(!quantiva_scalar_innovation_score_q(0, 0, 1, -1, &score) && score == 123u);
    CHECK(!quantiva_scalar_innovation_score_q(0, 0, 1, 1, NULL));
    return 0;
}

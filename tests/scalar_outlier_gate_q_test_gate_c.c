#include <quantiva/scalar_outlier_gate_q.h>
#include <limits.h>
#include <stddef.h>
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
int main(void)
{
    bool accepted = false;
    CHECK(quantiva_scalar_outlier_gate_q(0, 2, 3, 1, 1, &accepted) && accepted);
    CHECK(quantiva_scalar_outlier_gate_q(0, -2, 3, 1, 1, &accepted) && accepted);
    CHECK(quantiva_scalar_outlier_gate_q(0, 3, 3, 1, 1, &accepted) && !accepted);
    CHECK(quantiva_scalar_outlier_gate_q(5, 5, 3, 1, 0, &accepted) && accepted);
    CHECK(quantiva_scalar_outlier_gate_q(5, 6, 3, 1, 0, &accepted) && !accepted);
    CHECK(quantiva_scalar_outlier_gate_q(INT32_MIN, INT32_MAX, INT32_MAX, INT32_MAX,
                                   INT32_MAX, &accepted) && !accepted);
    CHECK(quantiva_scalar_outlier_gate_q(4, 4, INT32_MAX, 1, 0, &accepted) && accepted);
    accepted = true;
    CHECK(!quantiva_scalar_outlier_gate_q(0, 0, 0, 0, 1, &accepted) && accepted);
    CHECK(!quantiva_scalar_outlier_gate_q(0, 0, -1, 1, 1, &accepted) && accepted);
    CHECK(!quantiva_scalar_outlier_gate_q(0, 0, 1, -1, 1, &accepted) && accepted);
    CHECK(!quantiva_scalar_outlier_gate_q(0, 0, 1, 1, -1, &accepted) && accepted);
    CHECK(!quantiva_scalar_outlier_gate_q(0, 0, 1, 1, 1, NULL));
    return 0;
}

#include "quantiva/error_feedback_quantize_i32.h"
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t e = 0, q = 99;
    CHECK(quantiva_error_feedback_quantize_i32(2, 4, &e, &q) && q == 0 && e == 2);
    CHECK(quantiva_error_feedback_quantize_i32(2, 4, &e, &q) && q == 4 && e == 0);
    CHECK(quantiva_error_feedback_quantize_i32(-2, 4, &e, &q) && q == 0 && e == -2);
    CHECK(quantiva_error_feedback_quantize_i32(-2, 4, &e, &q) && q == -4 && e == 0);
    e = 7; q = 99;
    CHECK(!quantiva_error_feedback_quantize_i32(1, 0, &e, &q) && e == 7 && q == 99);
    CHECK(!quantiva_error_feedback_quantize_i32(1, 3, 0, &q));
    CHECK(!quantiva_error_feedback_quantize_i32(1, 3, &e, 0));
    return 0;
}

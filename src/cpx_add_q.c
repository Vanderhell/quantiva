#include "quantiva/cpx_add_q.h"
#include <stddef.h>

bool quantiva_cpx_add_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result)
{
    quantiva_cpx_q temporary;
    int64_t real_sum;
    int64_t imag_sum;

    if (a == NULL || b == NULL || result == NULL) return false;
    real_sum = (int64_t)a->real + (int64_t)b->real;
    imag_sum = (int64_t)a->imag + (int64_t)b->imag;
    if (real_sum < INT32_MIN || real_sum > INT32_MAX ||
        imag_sum < INT32_MIN || imag_sum > INT32_MAX) return false;
    temporary.real = (int32_t)real_sum;
    temporary.imag = (int32_t)imag_sum;
    *result = temporary;
    return true;
}

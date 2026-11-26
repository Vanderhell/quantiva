#include "quantiva/cpx_sub_q.h"
#include <stddef.h>

bool quantiva_cpx_sub_q(const quantiva_cpx_q *a, const quantiva_cpx_q *b, quantiva_cpx_q *result)
{
    quantiva_cpx_q temporary;
    int64_t real_difference;
    int64_t imag_difference;

    if (a == NULL || b == NULL || result == NULL) return false;
    real_difference = (int64_t)a->real - (int64_t)b->real;
    imag_difference = (int64_t)a->imag - (int64_t)b->imag;
    if (real_difference < INT32_MIN || real_difference > INT32_MAX ||
        imag_difference < INT32_MIN || imag_difference > INT32_MAX) return false;
    temporary.real = (int32_t)real_difference;
    temporary.imag = (int32_t)imag_difference;
    *result = temporary;
    return true;
}

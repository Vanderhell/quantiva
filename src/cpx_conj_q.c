#include "quantiva/cpx_conj_q.h"
#include <limits.h>
#include <stddef.h>

bool quantiva_cpx_conj_q(const quantiva_cpx_q *input, quantiva_cpx_q *result)
{
    quantiva_cpx_q temporary;
    if (input == NULL || result == NULL || input->imag == INT32_MIN) return false;
    temporary.real = input->real;
    temporary.imag = -input->imag;
    *result = temporary;
    return true;
}

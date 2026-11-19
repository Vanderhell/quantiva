#include "pc_cpx_conj_q.h"
#include <limits.h>
#include <stddef.h>

bool pc_cpx_conj_q(const pc_cpx_q *input, pc_cpx_q *result)
{
    pc_cpx_q temporary;
    if (input == NULL || result == NULL || input->imag == INT32_MIN) return false;
    temporary.real = input->real;
    temporary.imag = -input->imag;
    *result = temporary;
    return true;
}

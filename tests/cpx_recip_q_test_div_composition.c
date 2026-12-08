#include <quantiva/cpx_recip_q.h>
#include <quantiva/cpx_div_q.h>
#include <limits.h>

int main(void)
{
    const quantiva_cpx_q input = {INT32_MIN, 0};
    quantiva_cpx_q exact, composed;
    const quantiva_cpx_q unity_q30 = {INT32_C(1) << 30, 0};
    const quantiva_cpx_q unity_q31_approx = {INT32_MAX, 0};
    if (!quantiva_cpx_recip_q(&input, 30u, &exact) ||
        !quantiva_cpx_div_q(&unity_q30, &input, 30u, &composed) ||
        exact.real != composed.real || exact.imag != composed.imag) return 1;
    if (!quantiva_cpx_recip_q(&input, 31u, &exact) ||
        !quantiva_cpx_div_q(&unity_q31_approx, &input, 31u, &composed)) return 2;
    if (exact.real != INT32_MIN || exact.imag != 0 ||
        composed.real != INT32_MIN + 1 || composed.imag != 0) return 3;
    return 0;
}

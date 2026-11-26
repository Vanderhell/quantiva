#include "quantiva/quadrature_nco_q.h"
#include <assert.h>
#include <stdint.h>
int main(void)
{
    const int32_t table[] = {0, 100, 0, -100};
    uint32_t phase = UINT32_C(0xfffffff0);
    int32_t i, q;
    for (uint32_t n = 0; n < 1000000u; ++n) {
        assert(quantiva_experiment_quadrature_nco_q(table, 4u, &phase,
                  UINT32_C(0x9e3779b9), &i, &q));
    }
    assert(phase == UINT32_C(0xfffffff0) + UINT32_C(0x9e3779b9) * UINT32_C(1000000));
    return 0;
}

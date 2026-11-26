#include <stddef.h>
#include "quantiva/charge_balance_need_q.h"

#include <stdint.h>

bool quantiva_charge_balance_need_q(const int32_t *cell_q, size_t count,
                              uint32_t *spread_q)
{
    int32_t minimum, maximum;
    int64_t difference;
    size_t i;

    if (cell_q == NULL || spread_q == NULL || count < 2u || count > 32u)
        return false;

    minimum = cell_q[0];
    maximum = cell_q[0];
    for (i = 1u; i < count; ++i) {
        if (cell_q[i] < minimum) minimum = cell_q[i];
        if (cell_q[i] > maximum) maximum = cell_q[i];
    }

    difference = (int64_t)maximum - (int64_t)minimum;
    if (difference < 0 || (uint64_t)difference > UINT32_MAX) return false;
    *spread_q = (uint32_t)difference;
    return true;
}

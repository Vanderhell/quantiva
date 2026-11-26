#include "quantiva/charge_balance_need_q.h"
#include <stdint.h>

int main(void)
{
    const int32_t samples[] = {INT32_MIN, -1, INT32_MAX};
    uint32_t spread = 0u;
    if (!quantiva_charge_balance_need_q(samples, 3u, &spread)) return 1;
    if (spread != UINT32_MAX) return 2;
    if (quantiva_charge_balance_need_q(samples, 1u, &spread)) return 3;
    if (spread != UINT32_MAX) return 4;
    return 0;
}

#include "quantiva/eth_serialization_delay_q.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t bits;
    uint32_t rate;
    uint64_t result;
    while (scanf("%" SCNu32 " %" SCNu32, &bits, &rate) == 2) {
        if (!quantiva_eth_serialization_delay_q(bits, rate, &result)) return 2;
        if (printf("%" PRIu64 "\n", result) < 0) return 3;
    }
    return ferror(stdin) || ferror(stdout) ? 4 : 0;
}

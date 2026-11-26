#include "quantiva/tau_from_decay_q.h"
#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    uint32_t output = UINT32_C(0xA5A5A5A5);
    assert(quantiva_tau_from_decay_q(24109u, &output));
    assert(output == 1u);
    assert(quantiva_tau_from_decay_q(65535u, &output));
    assert(output == 65535u);
    assert(!quantiva_tau_from_decay_q(24108u, &output));
    assert(output == 65535u);
    assert(!quantiva_tau_from_decay_q(65536u, &output));
    assert(output == 65535u);
    assert(!quantiva_tau_from_decay_q(24109u, NULL));
    return 0;
}

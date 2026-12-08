#include <quantiva/halflife_from_decay_q.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    static const uint32_t retention[] = {32768u, 46341u, 55109u,
                                         60097u, 62757u, 65535u};
    static const uint32_t expected[] = {1u, 2u, 4u, 8u, 16u, 45426u};
    uint32_t output = UINT32_C(0xA5A5A5A5);
    unsigned i;
    for (i = 0u; i < sizeof(retention) / sizeof(retention[0]); ++i) {
        assert(quantiva_halflife_from_decay_q(retention[i], &output));
        assert(output == expected[i]);
    }
    assert(!quantiva_halflife_from_decay_q(32767u, &output));
    assert(output == 45426u);
    assert(!quantiva_halflife_from_decay_q(65536u, &output));
    assert(output == 45426u);
    assert(!quantiva_halflife_from_decay_q(32768u, NULL));
    return 0;
}

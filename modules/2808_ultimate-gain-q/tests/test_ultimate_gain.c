#include <stddef.h>
#include "pc_ultimate_gain_q.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    int32_t result = 123;
    CHECK(pc_ultimate_gain_q(65536, 65536, &result));
    CHECK(result == 83443);
    CHECK(pc_ultimate_gain_q(32768, 65536, &result));
    CHECK(result == 41722);
    CHECK(pc_ultimate_gain_q(65536, 131072, &result));
    CHECK(result == 41722);
    CHECK(!pc_ultimate_gain_q(0, 65536, &result) && result == 41722);
    CHECK(!pc_ultimate_gain_q(65536, 0, &result) && result == 41722);
    CHECK(!pc_ultimate_gain_q(-1, 1, &result) && result == 41722);
    CHECK(!pc_ultimate_gain_q(1, 1, NULL));
    CHECK(!pc_ultimate_gain_q(INT32_MAX, 1, &result) && result == 41722);
    CHECK(pc_ultimate_gain_q(INT32_MAX, INT32_MAX, &result));
    CHECK(result == 83443);
    puts("relay ultimate gain vectors/boundaries: PASS");
    return 0;
}

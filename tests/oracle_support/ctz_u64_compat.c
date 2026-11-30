#include <stdint.h>

/* Independent test-only compatibility oracle for preserved module tests. */
uint32_t quantiva_test_ctz_u64(uint64_t value)
{
    uint32_t count = 0u;
    if (value == 0u) return 64u;
    while ((value & UINT64_C(1)) == 0u) {
        ++count;
        value >>= 1;
    }
    return count;
}

#include <stddef.h>
#include "quantiva/queue_headroom_u32.h"
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)

int main(void)
{
    uint32_t result = UINT32_C(0xA5A5A5A5);
    CHECK(!quantiva_queue_headroom_u32(0u, 0u, &result));
    CHECK(result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_queue_headroom_u32(4u, 5u, &result));
    CHECK(result == UINT32_C(0xA5A5A5A5));
    CHECK(!quantiva_queue_headroom_u32(4u, 0u, NULL));
    for (uint32_t capacity = 1u; capacity <= 255u; ++capacity) {
        for (uint32_t used = 0u; used <= capacity; ++used) {
            CHECK(quantiva_queue_headroom_u32(capacity, used, &result));
            CHECK(result == capacity - used);
        }
    }
    CHECK(quantiva_queue_headroom_u32(UINT32_MAX, 0u, &result));
    CHECK(result == UINT32_MAX);
    CHECK(quantiva_queue_headroom_u32(UINT32_MAX, UINT32_MAX, &result));
    CHECK(result == 0u);
    return 0;
}

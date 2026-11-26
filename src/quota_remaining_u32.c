#include "quantiva/quota_remaining_u32.h"
#include <stddef.h>
bool quantiva_quota_remaining_u32(uint32_t quota, uint32_t consumed,
                            uint32_t *remaining)
{
    if (remaining == NULL) return false;
    *remaining = consumed >= quota ? 0u : quota - consumed;
    return true;
}

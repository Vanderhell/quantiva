#ifndef QUANTIVA_API_QUOTA_REMAINING_U32_H
#define QUANTIVA_API_QUOTA_REMAINING_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_quota_remaining_u32(uint32_t quota, uint32_t consumed,
                            uint32_t *remaining);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUOTA_REMAINING_U32_H */


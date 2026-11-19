#ifndef RM_QUOTA_REMAINING_U32_H
#define RM_QUOTA_REMAINING_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_quota_remaining_u32(uint32_t quota, uint32_t consumed,
                            uint32_t *remaining);
#endif

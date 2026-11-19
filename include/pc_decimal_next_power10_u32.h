#ifndef RM_DECIMAL_NEXT_POWER10_U32_H
#define RM_DECIMAL_NEXT_POWER10_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Return the least power of ten >= value; on overflow preserve *result. */
bool pc_decimal_next_power10_u32(uint32_t value, uint32_t *result);
#endif

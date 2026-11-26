#ifndef RM_DECIMAL_IS_POWER10_U32_H
#define RM_DECIMAL_IS_POWER10_U32_H
#include <stdbool.h>
#include <stdint.h>

/* True exactly for 1, 10, ..., 1,000,000,000; zero is false. */
bool pc_decimal_is_power10_u32(uint32_t value);
#endif

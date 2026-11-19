#ifndef RM_DECIMAL_PREV_POWER10_U32_H
#define RM_DECIMAL_PREV_POWER10_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Return the greatest power of ten <= value; zero fails without writing. */
bool pc_decimal_prev_power10_u32(uint32_t value, uint32_t *result);
#endif

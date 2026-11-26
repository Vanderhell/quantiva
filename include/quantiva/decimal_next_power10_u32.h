#ifndef QUANTIVA_API_DECIMAL_NEXT_POWER10_U32_H
#define QUANTIVA_API_DECIMAL_NEXT_POWER10_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the least power of ten >= value; on overflow preserve *result. */
bool quantiva_decimal_next_power10_u32(uint32_t value, uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_DECIMAL_NEXT_POWER10_U32_H */


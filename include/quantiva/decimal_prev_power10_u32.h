#ifndef QUANTIVA_API_DECIMAL_PREV_POWER10_U32_H
#define QUANTIVA_API_DECIMAL_PREV_POWER10_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the greatest power of ten <= value; zero fails without writing. */
bool quantiva_decimal_prev_power10_u32(uint32_t value, uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_DECIMAL_PREV_POWER10_U32_H */


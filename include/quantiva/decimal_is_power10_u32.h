#ifndef QUANTIVA_API_DECIMAL_IS_POWER10_U32_H
#define QUANTIVA_API_DECIMAL_IS_POWER10_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* True exactly for 1, 10, ..., 1,000,000,000; zero is false. */
bool quantiva_decimal_is_power10_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_DECIMAL_IS_POWER10_U32_H */


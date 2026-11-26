#ifndef QUANTIVA_API_CTZ_U64_H
#define QUANTIVA_API_CTZ_U64_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Count trailing zero bits; the defined result for zero is 64. */
uint32_t quantiva_ctz_u64(uint64_t value);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CTZ_U64_H */


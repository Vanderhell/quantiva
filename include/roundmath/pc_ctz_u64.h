#ifndef RM_CTZ_U64_H
#define RM_CTZ_U64_H

#include <stdint.h>

/* Count trailing zero bits; the defined result for zero is 64. */
uint32_t pc_ctz_u64(uint64_t value);

#endif

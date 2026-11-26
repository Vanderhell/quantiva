#ifndef QUANTIVA_API_MOD_LERP_U32_H
#define QUANTIVA_API_MOD_LERP_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool quantiva_mod_lerp_u32(uint32_t from, uint32_t to, uint64_t fraction_q32,
                     uint32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_MOD_LERP_U32_H */


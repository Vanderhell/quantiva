#ifndef RM_MOD_LERP_U32_H
#define RM_MOD_LERP_U32_H
#include <stdbool.h>
#include <stdint.h>
bool pc_mod_lerp_u32(uint32_t from, uint32_t to, uint64_t fraction_q32,
                     uint32_t *value);
#endif

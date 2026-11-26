#ifndef RM_AABB3_EXPAND_I32_H
#define RM_AABB3_EXPAND_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Symmetrically expand valid closed 3D AABB by amount on every face.
 * Failure (invalid box, any overflow, null/aliased outputs) writes nothing. */
bool pc_aabb3_expand_i32(int32_t x0,int32_t y0,int32_t z0,
                         int32_t x1,int32_t y1,int32_t z1,uint32_t amount,
                         int32_t out[6]);
#endif

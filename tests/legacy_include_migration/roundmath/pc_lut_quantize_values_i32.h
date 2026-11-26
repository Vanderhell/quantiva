#ifndef RM_LUT_QUANTIZE_VALUES_I32_H
#define RM_LUT_QUANTIZE_VALUES_I32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Map values in [lower, upper] to nearest-even codes [0, levels-1].
 * Requires lower < upper and 2 <= levels <= 65536. Failure leaves output unchanged.
 * Input and uint16 output arrays must be disjoint; null is allowed only when count is zero. */
bool pc_lut_quantize_values_i32(const int32_t *input, size_t count,
                                int32_t lower, int32_t upper, uint32_t levels,
                                uint16_t *output);
#endif

#ifndef RM_Q_DECIMAL_ERROR_H
#define RM_Q_DECIMAL_ERROR_H
#include <stdbool.h>
#include <stdint.h>
/* Exact signed error q_raw/2^f - decimal_coefficient/10^p.
 * Output is a non-reduced rational; f <= 31 and p <= 9. */
typedef struct { int64_t numerator; uint64_t denominator; } pc_decimal_error;
bool pc_q_decimal_error(int32_t q_raw, unsigned f, int32_t coefficient,
                        unsigned p, pc_decimal_error *out);
#endif

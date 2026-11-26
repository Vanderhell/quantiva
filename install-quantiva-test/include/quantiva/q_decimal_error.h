#ifndef QUANTIVA_API_Q_DECIMAL_ERROR_H
#define QUANTIVA_API_Q_DECIMAL_ERROR_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Exact signed error q_raw/2^f - decimal_coefficient/10^p.
 * Output is a non-reduced rational; f <= 31 and p <= 9. */
typedef struct { int64_t numerator; uint64_t denominator; } quantiva_decimal_error;
bool quantiva_q_decimal_error(int32_t q_raw, unsigned f, int32_t coefficient,
                        unsigned p, quantiva_decimal_error *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_DECIMAL_ERROR_H */


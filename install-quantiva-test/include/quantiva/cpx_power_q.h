#ifndef QUANTIVA_API_CPX_POWER_Q_H
#define QUANTIVA_API_CPX_POWER_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Nonnegative integer power; every internal product uses quantiva_cpx_mul_q's
 * nearest-even rounding. Failure leaves result unchanged. */
bool quantiva_cpx_power_q(const quantiva_cpx_q *base, uint32_t exponent,
                    unsigned fractional_bits, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_POWER_Q_H */


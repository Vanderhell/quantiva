#ifndef QUANTIVA_API_CPX_CORRELATE2_Q_H
#define QUANTIVA_API_CPX_CORRELATE2_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Exact two-term sum a[k]*conj(b[k]), rescaled and rounded once. */
bool quantiva_cpx_correlate2_q(const quantiva_cpx_q a[2], const quantiva_cpx_q b[2],
                         unsigned fractional_bits, quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_CORRELATE2_Q_H */


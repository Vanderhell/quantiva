#ifndef QUANTIVA_API_CPX_RECIP_Q_H
#define QUANTIVA_API_CPX_RECIP_Q_H

#include <stdbool.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


bool quantiva_cpx_recip_q(const quantiva_cpx_q *input, unsigned fractional_bits,
                    quantiva_cpx_q *result);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_RECIP_Q_H */


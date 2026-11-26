#ifndef QUANTIVA_API_CPX_MAG_Q_H
#define QUANTIVA_API_CPX_MAG_Q_H

#include <stdbool.h>
#include <stdint.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif


bool quantiva_cpx_mag_q(const quantiva_cpx_q *value, uint32_t *magnitude_q);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_MAG_Q_H */


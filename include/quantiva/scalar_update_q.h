#ifndef QUANTIVA_API_SCALAR_UPDATE_Q_H
#define QUANTIVA_API_SCALAR_UPDATE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 scalar measurement correction with Q16.16 gain in [0,1]. */
bool quantiva_scalar_update_q(int32_t prior_q16_16, int32_t measurement_q16_16,
                        int32_t gain_q16_16, int32_t *updated_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_SCALAR_UPDATE_Q_H */


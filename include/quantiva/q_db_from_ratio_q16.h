#ifndef QUANTIVA_API_Q_DB_FROM_RATIO_Q16_H
#define QUANTIVA_API_Q_DB_FROM_RATIO_Q16_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Positive Q16.16 amplitude ratio -> Q16.16 dB (20*log10), nearest-even. */
bool quantiva_q_db_from_ratio_q16(int32_t ratio, int32_t *db);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_DB_FROM_RATIO_Q16_H */


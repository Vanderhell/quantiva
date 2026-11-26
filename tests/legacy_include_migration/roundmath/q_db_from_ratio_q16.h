#ifndef RM_Q_DB_FROM_RATIO_Q16_H
#define RM_Q_DB_FROM_RATIO_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Positive Q16.16 amplitude ratio -> Q16.16 dB (20*log10), nearest-even. */
bool pc_q_db_from_ratio_q16(int32_t ratio, int32_t *db);
#endif

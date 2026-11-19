#ifndef RM_Q_RATIO_FROM_DB_Q16_H
#define RM_Q_RATIO_FROM_DB_Q16_H
#include <stdbool.h>
#include <stdint.h>
/* Q16.16 dB -> positive Q16.16 amplitude ratio 10^(dB/20), approximate 10^(dB/20); exhaustive error <= 2 output raw codes. */
bool pc_q_ratio_from_db_q16(int32_t db, int32_t *ratio);
#endif

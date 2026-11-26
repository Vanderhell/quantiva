#ifndef RM_CHARGE_BALANCE_NEED_Q_H
#define RM_CHARGE_BALANCE_NEED_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return max(cell_q)-min(cell_q), in the same Q scale as the caller values.
 * Accept 2..32 signed Q values. False for null pointers or invalid count;
 * failure leaves *spread_q unchanged. Output must not overlap the input. */
bool pc_charge_balance_need_q(const int32_t *cell_q, size_t count,
                              uint32_t *spread_q);

#endif

#ifndef RM_ROOT_ENDPOINT_CHOOSE_Q_H
#define RM_ROOT_ENDPOINT_CHOOSE_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Choose the endpoint with the smaller absolute residual. Requires lo<hi
 * and either an endpoint root or a strict sign change. Ties choose lo. */
bool pc_root_endpoint_choose_q(int32_t lo_q, int32_t hi_q,
                              int32_t f_lo_q, int32_t f_hi_q,
                              int32_t *chosen_q);
#endif

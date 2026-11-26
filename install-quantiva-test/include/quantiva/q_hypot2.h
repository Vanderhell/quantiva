#ifndef QUANTIVA_API_Q_HYPOT2_H
#define QUANTIVA_API_Q_HYPOT2_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Q16.16 hypot; nearest-even, false on output overflow, atomic on failure. */
bool quantiva_q_hypot2(int32_t x, int32_t y, int32_t *out);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_Q_HYPOT2_H */


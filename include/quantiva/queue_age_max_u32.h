#ifndef QUANTIVA_API_QUEUE_AGE_MAX_U32_H
#define QUANTIVA_API_QUEUE_AGE_MAX_U32_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Compute maximum modular age of a nonempty timestamp snapshot. Every age
 * must be less than 2^31 ticks; failure preserves *max_age. */
bool quantiva_queue_age_max_u32(uint32_t now, const uint32_t *enqueue_ticks,
                          size_t count, uint32_t *max_age);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_QUEUE_AGE_MAX_U32_H */


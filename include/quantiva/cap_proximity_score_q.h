#ifndef QUANTIVA_API_CAP_PROXIMITY_SCORE_Q_H
#define QUANTIVA_API_CAP_PROXIMITY_SCORE_Q_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Map touch_delta linearly between detect_threshold and
 * full_contact_threshold to clamped Q16.16 [0,65536], nearest-even inside
 * the interval. Requires detect < full and non-NULL output; failure unchanged. */
bool quantiva_cap_proximity_score_q(int32_t touch_delta,
                              int32_t detect_threshold,
                              int32_t full_contact_threshold,
                              uint32_t *score_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CAP_PROXIMITY_SCORE_Q_H */


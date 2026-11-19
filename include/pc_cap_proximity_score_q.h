/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_CAP_PROXIMITY_SCORE_Q_H
#define PC_COLLECTION2_CAP_PROXIMITY_SCORE_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_cap_proximity_score_q(int32_t touch_delta,
                              int32_t detect_threshold,
                              int32_t full_contact_threshold,
                              uint32_t *score_q16_16);
#endif

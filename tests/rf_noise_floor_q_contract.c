#include <quantiva/rf_noise_floor_q.h>

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t out = 123;
    int32_t previous;
    int32_t current;
    if (!quantiva_rf_noise_floor_q(1u, 0, &out) || out >= 0) return 1;
    out = 123;
    if (quantiva_rf_noise_floor_q(0u, 0, &out) || out != 123) return 2;
    if (quantiva_rf_noise_floor_q(1u, -1, &out) || out != 123) return 3;
    if (quantiva_rf_noise_floor_q(1u, 50 * 65536 + 1, &out) || out != 123) return 4;
    if (quantiva_rf_noise_floor_q(1u, 0, NULL)) return 5;
    if (!quantiva_rf_noise_floor_q(UINT32_MAX, 50 * 65536, &out)) return 6;
    if (!quantiva_rf_noise_floor_q(1u, 0, &previous)) return 7;
    for (uint32_t bandwidth = 2u; bandwidth <= 4096u; ++bandwidth) {
        if (!quantiva_rf_noise_floor_q(bandwidth, 0, &current)) return 8;
        if (current < previous) return 9;
        previous = current;
    }
    if (!quantiva_rf_noise_floor_q(125000u, 0, &previous)) return 10;
    if (!quantiva_rf_noise_floor_q(125000u, 65536, &current)) return 11;
    if (current != previous + 65536) return 12;
    return 0;
}

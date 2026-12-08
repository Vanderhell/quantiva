#include <quantiva/rf_path_loss_fspl_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    int32_t out = 123;
    int32_t previous;
    int32_t current;
    if (!quantiva_rf_path_loss_fspl_q(1000u, 868000000u, &out)) return 1;
    if (out < 0) return 2;
    out = 123;
    if (quantiva_rf_path_loss_fspl_q(0u, 1u, &out) || out != 123) return 3;
    if (quantiva_rf_path_loss_fspl_q(1u, 0u, &out) || out != 123) return 4;
    if (quantiva_rf_path_loss_fspl_q(1u, 1u, NULL)) return 4;
    if (!quantiva_rf_path_loss_fspl_q(1u, 1u, &out) || out >= 0) return 5;
    if (!quantiva_rf_path_loss_fspl_q(UINT32_MAX, UINT32_MAX, &out)) return 6;
    if (!quantiva_rf_path_loss_fspl_q(1u, 868000000u, &previous)) return 7;
    for (uint32_t distance = 2u; distance <= 4096u; ++distance) {
        if (!quantiva_rf_path_loss_fspl_q(distance, 868000000u, &current)) return 8;
        if (current < previous) return 9;
        previous = current;
    }
    if (!quantiva_rf_path_loss_fspl_q(1000u, 1u, &previous)) return 10;
    for (uint32_t frequency = 2u; frequency <= 4096u; ++frequency) {
        if (!quantiva_rf_path_loss_fspl_q(1000u, frequency, &current)) return 11;
        if (current < previous) return 12;
        previous = current;
    }
    return 0;
}

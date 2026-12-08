#include <stdint.h>
#include <quantiva/kalman2_update_vel_q.h>

int main(void)
{
    int32_t out = 91;
    if (!quantiva_kalman2_update_vel_q(0, 0, 3, 32768, &out) || out != 2) return 1;
    out = 91;
    if (quantiva_kalman2_update_vel_q(INT32_MAX, INT32_MAX, INT32_MIN,
                                65537, &out) || out != 91) return 2;
    if (quantiva_kalman2_update_vel_q(0, 0, 0, 0, 0) != 0) return 3;
    return 0;
}

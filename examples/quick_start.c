#include <quantiva/q_convert_sat.h>

#include <stdio.h>

int main(void)
{
    int32_t rounded;
    if (!quantiva_q_convert_sat(98304, 16u, 0u, &rounded)) return 1;
    printf("rounded fixed-point value: %ld\n", (long)rounded);
    return rounded == 2 ? 0 : 1;
}


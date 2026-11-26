#include <quantiva/q_to_i32_round.h>

#include <stdio.h>

int main(void)
{
    int32_t rounded;
    if (!quantiva_q_to_i32_round(98304, 16u, &rounded)) return 1;
    printf("rounded fixed-point value: %ld\n", (long)rounded);
    return rounded == 2 ? 0 : 1;
}


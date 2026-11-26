#include <quantiva/q_to_i32_round.h>
int main(void) { int32_t value; return quantiva_q_to_i32_round(98304, 16u, &value) && value == 2 ? 0 : 1; }

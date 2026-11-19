#include <stdbool.h>
#include <stdint.h>
bool pc_q_mul_round_even(int32_t, int32_t, unsigned, int32_t *);
int32_t pc_q_leaky_relu_composition(int32_t x) { int32_t y; return x >= 0 ? x : (pc_q_mul_round_even(x, 8192, 16, &y) ? y : 0); }

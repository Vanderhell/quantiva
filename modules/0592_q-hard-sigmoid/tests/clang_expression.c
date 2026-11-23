#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <limits.h>
#include <stdio.h>
bool pc_q_div_round_even(int32_t,int32_t,unsigned,int32_t*);
bool pc_q_hard_sigmoid_expression(int32_t x,int32_t*out){int32_t q;if(!out)return false;if(x<=-196608){*out=0;return true;}if(x>=196608){*out=65536;return true;}if(!pc_q_div_round_even(x,6,0,&q))return false;*out=q+32768;return true;}

static int32_t oracle(int32_t x)
{
    int64_t q;
    int64_t r;
    int64_t magnitude;
    if (x <= -196608) return 0;
    if (x >= 196608) return 65536;
    q = (int64_t)x / 6;
    r = (int64_t)x % 6;
    magnitude = r < 0 ? -r : r;
    if (2 * magnitude > 6 ||
        (2 * magnitude == 6 && (q & INT64_C(1)) != 0)) {
        q += x < 0 ? -1 : 1;
    }
    return (int32_t)(q + 32768);
}

int main(void)
{
    static const int32_t edges[] = {
        INT32_MIN, -196609, -196608, -5, -3, -1, 0, 1, 3, 5,
        196607, 196608, 196609, INT32_MAX
    };
    uint32_t state = UINT32_C(0x592cafe1);
    unsigned i;
    for (i = 0u; i < sizeof edges / sizeof edges[0]; ++i) {
        int32_t actual = -1;
        if (!pc_q_hard_sigmoid_expression(edges[i], &actual) ||
            actual != oracle(edges[i])) return 1;
    }
    for (i = 0u; i < 100000u; ++i) {
        int32_t x;
        int32_t actual = -1;
        state ^= state << 13; state ^= state >> 17; state ^= state << 5;
        x = (int32_t)state;
        if (!pc_q_hard_sigmoid_expression(x, &actual) || actual != oracle(x)) return 2;
    }
    if (pc_q_hard_sigmoid_expression(0, NULL)) return 3;
    puts("PASS: independent nearest-even hard-sigmoid expression checks");
    return 0;
}

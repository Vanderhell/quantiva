#include "quantiva/compress_savings_q.h"
#include <stdint.h>
int main(void) {
    int32_t q = 123;
    if (!quantiva_compress_savings_q(1000u, 400u, &q) || q != 39322) return 1;
    if (!quantiva_compress_savings_q(131072u, 131071u, &q) || q != 0) return 2;
    if (!quantiva_compress_savings_q(1u, 32769u, &q) || q != INT32_MIN) return 3;
    if (quantiva_compress_savings_q(1u, 32770u, &q) || q != INT32_MIN) return 4;
    if (quantiva_compress_savings_q(0u, 0u, &q) || q != INT32_MIN) return 5;
    return 0;
}

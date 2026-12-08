#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <quantiva/cpx_mul_q.h>

static uint32_t next_random(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13u;
    x ^= x >> 17u;
    x ^= x << 5u;
    *state = x;
    return x;
}

static int32_t next_i32(uint32_t *state)
{
    const uint32_t raw = next_random(state);
    const int64_t value = raw <= (uint32_t)INT32_MAX
        ? (int64_t)raw : (int64_t)raw - INT64_C(4294967296);
    return (int32_t)value;
}

static int rounded_reference(int64_t value, unsigned bits, int32_t *out)
{
    const uint64_t divisor = UINT64_C(1) << bits;
    const uint64_t magnitude = value < 0 ? UINT64_C(0) - (uint64_t)value
                                         : (uint64_t)value;
    uint64_t q = magnitude / divisor;
    const uint64_t r = magnitude % divisor;
    if (r > divisor - r || (r == divisor - r && (q & 1u) != 0u)) ++q;
    if (value < 0) {
        if (q > (uint64_t)INT32_MAX + UINT64_C(1)) return 0;
        *out = (int32_t)(-(int64_t)q);
    } else {
        if (q > (uint64_t)INT32_MAX) return 0;
        *out = (int32_t)q;
    }
    return 1;
}

static int add_reference(int64_t a, int64_t b, int64_t *out)
{
    if ((b > 0 && a > INT64_MAX - b) ||
        (b < 0 && a < INT64_MIN - b)) return 0;
    *out = a + b;
    return 1;
}

static int sub_reference(int64_t a, int64_t b, int64_t *out)
{
    if ((b < 0 && a > INT64_MAX + b) ||
        (b > 0 && a < INT64_MIN + b)) return 0;
    *out = a - b;
    return 1;
}

static int check(int32_t ar, int32_t ai, int32_t br, int32_t bi, unsigned bits)
{
    const int64_t ac = (int64_t)ar * br;
    const int64_t bd = (int64_t)ai * bi;
    const int64_t ad = (int64_t)ar * bi;
    const int64_t bc = (int64_t)ai * br;
    int64_t real_num, imag_num;
    int32_t real_expected = 0, imag_expected = 0;
    quantiva_cpx_q a = {ar, ai}, b = {br, bi};
    quantiva_cpx_q out = {INT32_C(0x12345678), -INT32_C(0x1234567)};
    const quantiva_cpx_q sentinel = out;
    const int valid = sub_reference(ac, bd, &real_num) &&
                      add_reference(ad, bc, &imag_num) &&
                      rounded_reference(real_num, bits, &real_expected) &&
                      rounded_reference(imag_num, bits, &imag_expected);
    const int actual = quantiva_cpx_mul_q(&a, &b, bits, &out);
    if (actual != valid) return 1;
    if (valid && (out.real != real_expected || out.imag != imag_expected)) return 2;
    if (!valid && (out.real != sentinel.real || out.imag != sentinel.imag)) return 3;
    return 0;
}

int main(void)
{
    static const int32_t edge[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    static const unsigned scales[] = {0u, 1u, 16u, 31u};
    uint32_t i, j, k, l, n, state = UINT32_C(0x3283c0de);
    for (i = 0u; i < 7u; ++i)
        for (j = 0u; j < 7u; ++j)
            for (k = 0u; k < 7u; ++k)
                for (l = 0u; l < 7u; ++l)
                    for (n = 0u; n < 4u; ++n) {
                        const int r = check(edge[i], edge[j], edge[k], edge[l], scales[n]);
                        if (r != 0) return 10 + r;
                    }
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        const unsigned bits = next_random(&state) % 32u;
        const int r = check(next_i32(&state), next_i32(&state),
                            next_i32(&state), next_i32(&state), bits);
        if (r != 0) return 20 + r;
    }
    {
        quantiva_cpx_q a = {3, 4}, b = {5, 6};
        if (!quantiva_cpx_mul_q(&a, &b, 1u, &a) || a.real != -4 || a.imag != 19) return 30;
        if (!quantiva_cpx_mul_q(&b, &a, 1u, &b) || b.real != -67 || b.imag != 36) return 31;
        a.real = INT32_MAX; a.imag = 0;
        b.real = INT32_MAX; b.imag = 0;
        if (quantiva_cpx_mul_q(&a, &b, 0u, &a) || a.real != INT32_MAX || a.imag != 0) return 32;
        if (quantiva_cpx_mul_q(&a, &b, 32u, &a) || a.real != INT32_MAX || a.imag != 0) return 33;
        if (quantiva_cpx_mul_q(NULL, &b, 16u, &a)) return 34;
    }
    return 0;
}

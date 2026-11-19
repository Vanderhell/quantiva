#include "../include/pc_cpx_correlate2_q.h"
#include "../../3291_rm_cpx_dot_q/implementation/pc_cpx_dot_q.h"
#include <limits.h>
#include <stddef.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

static int equal(pc_cpx_q a, pc_cpx_q b)
{
    return a.real == b.real && a.imag == b.imag;
}

int main(void)
{
    pc_cpx_q a[2] = {{INT32_MIN, 0}, {INT32_MIN, 0}};
    pc_cpx_q b[2] = {{INT32_MIN, 0}, {INT32_MAX, 0}};
    pc_cpx_q out = {71, -93};
    const pc_cpx_q sentinel = out;
    pc_cpx_q single;
    CHECK(!pc_cpx_dot_q(&b[0], &a[0], 1u, &single));
    CHECK(!pc_cpx_dot_q(&b[1], &a[1], 1u, &single));
    CHECK(pc_cpx_correlate2_q(a, b, 1u, &out));
    CHECK(equal(out, (pc_cpx_q){INT32_C(1) << 30, 0}));
    CHECK(!pc_cpx_correlate2_q(a, b, 0u, &out) && equal(out, (pc_cpx_q){INT32_C(1) << 30, 0}));
    CHECK(!pc_cpx_correlate2_q(NULL, b, 1u, &out));
    CHECK(!pc_cpx_correlate2_q(a, b, 32u, &out));
    CHECK(!pc_cpx_correlate2_q(a, b, 1u, NULL));
    CHECK(pc_cpx_correlate2_q(a, b, 1u, &a[0]));
    CHECK(equal(a[0], (pc_cpx_q){INT32_C(1) << 30, 0}));
    a[0] = (pc_cpx_q){INT32_MIN, INT32_MIN};
    a[1] = a[0]; b[0] = a[0]; b[1] = a[0]; out = sentinel;
    CHECK(!pc_cpx_correlate2_q(a, b, 0u, &out) && equal(out, sentinel));
    a[0] = (pc_cpx_q){1, 0}; a[1] = a[0];
    b[0] = a[0]; b[1] = a[0];
    CHECK(pc_cpx_correlate2_q(a, b, 1u, &out));
    CHECK(equal(out, (pc_cpx_q){1, 0}));
    CHECK(pc_cpx_dot_q(&b[0], &a[0], 1u, &single) && single.real == 0);
    CHECK(pc_cpx_dot_q(&b[1], &a[1], 1u, &single) && single.real == 0);
    CHECK(pc_cpx_correlate2_q((pc_cpx_q[2]){{0, 0}, {0, 0}}, b,
                              31u, &out) && equal(out, (pc_cpx_q){0, 0}));
    return 0;
}

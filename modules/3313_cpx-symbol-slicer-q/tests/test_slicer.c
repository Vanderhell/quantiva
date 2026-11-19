#include "../include/pc_cpx_symbol_slicer_q.h"
#include <limits.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    static const pc_cpx_q qpsk[4] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    static const pc_cpx_q tie[3] = {{-1,0},{1,0},{-1,0}};
    static const pc_cpx_q extremes[2] = {
        {INT32_MAX,INT32_MAX}, {INT32_MIN,INT32_MIN}
    };
    size_t index = 99u;
    CHECK(pc_cpx_symbol_slicer_q((pc_cpx_q){-1,9}, qpsk, 4u, &index));
    CHECK(index == 1u);
    CHECK(pc_cpx_symbol_slicer_q((pc_cpx_q){0,0}, tie, 3u, &index));
    CHECK(index == 0u);
    CHECK(pc_cpx_symbol_slicer_q((pc_cpx_q){INT32_MIN,INT32_MIN},
                                 extremes, 2u, &index));
    CHECK(index == 1u);
    index = 99u;
    CHECK(!pc_cpx_symbol_slicer_q((pc_cpx_q){0,0}, NULL, 2u, &index));
    CHECK(index == 99u);
    CHECK(!pc_cpx_symbol_slicer_q((pc_cpx_q){0,0}, qpsk, 0u, &index));
    CHECK(index == 99u);
    CHECK(!pc_cpx_symbol_slicer_q((pc_cpx_q){0,0}, qpsk, 4u, NULL));
    return 0;
}

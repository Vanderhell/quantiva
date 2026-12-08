#include <quantiva/runtime_active_ratio_q.h>
#include <stdint.h>
int main(void)
{
    uint32_t out=UINT32_C(1234);
    if (quantiva_runtime_active_ratio_q(0u,0u,&out) || out!=UINT32_C(1234)) return 1;
    if (quantiva_runtime_active_ratio_q(2u,1u,&out) || out!=UINT32_C(1234)) return 2;
    if (quantiva_runtime_active_ratio_q(0u,1u,0)) return 3;
    if (!quantiva_runtime_active_ratio_q(0u,1u,&out) || out!=0u) return 4;
    if (!quantiva_runtime_active_ratio_q(UINT64_MAX,UINT64_MAX,&out) || out!=UINT32_C(65536)) return 5;
    if (!quantiva_runtime_active_ratio_q(1u,UINT64_C(131072),&out) || out!=0u) return 6;
    if (!quantiva_runtime_active_ratio_q(3u,UINT64_C(131072),&out) || out!=2u) return 7;
    if (!quantiva_runtime_active_ratio_q(5u,UINT64_C(131072),&out) || out!=2u) return 8;
    if (!quantiva_runtime_active_ratio_q(7u,UINT64_C(131072),&out) || out!=4u) return 9;
    return 0;
}

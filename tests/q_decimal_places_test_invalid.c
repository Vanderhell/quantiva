#include "quantiva/q_decimal_places.h"
#include <stdint.h>
int main(void)
{
    unsigned places=77u;
    if (quantiva_q_decimal_places(1,64u,&places) || places!=77u) return 1;
    if (quantiva_q_decimal_places(1,0u,0)) return 2;
    if (!quantiva_q_decimal_places(INT64_MIN,63u,&places) || places!=0u) return 3;
    if (!quantiva_q_decimal_places(1,63u,&places) || places!=63u) return 4;
    return 0;
}

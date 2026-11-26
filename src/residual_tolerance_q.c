#include "quantiva/residual_tolerance_q.h"
bool quantiva_residual_tolerance_q(int32_t residual,uint32_t tolerance){int64_t wide=residual;uint64_t magnitude=(uint64_t)(wide<0?-wide:wide);return magnitude<=tolerance;}

#include "quantiva/q_convert_sat.h"
#include "internal/q_arithmetic_support.h"
#include "quantiva/saturating_cast_i64_i32.h"
#include <stddef.h>
bool quantiva_q_convert_sat(int32_t raw,unsigned src,unsigned dst,int32_t*out){int64_t factor,wide;if(out==NULL||src>31u||dst>31u)return false;if(dst<src)return quantiva_internal_q_to_i32_round(raw,src-dst,out);factor=INT64_C(1)<<(dst-src);wide=(int64_t)raw*factor;*out=quantiva_saturating_cast_i64_i32(wide);return true;}

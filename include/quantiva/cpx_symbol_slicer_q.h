#ifndef QUANTIVA_API_CPX_SYMBOL_SLICER_Q_H
#define QUANTIVA_API_CPX_SYMBOL_SLICER_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <quantiva/cpx_q.h>

#ifdef __cplusplus
extern "C" {
#endif



/* Select the closest same-scale constellation entry by Euclidean distance.
 * Equal distances select the lowest index. Null/empty input fails without
 * modifying *selected_index. The caller owns the array and bounds count. */
bool quantiva_cpx_symbol_slicer_q(quantiva_cpx_q sample, const quantiva_cpx_q *constellation,
                            size_t count, size_t *selected_index);


#ifdef __cplusplus
}
#endif

#endif /* QUANTIVA_API_CPX_SYMBOL_SLICER_Q_H */


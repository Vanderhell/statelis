#ifndef RM_APPROX_MEAN_ERROR_Q_H
#define RM_APPROX_MEAN_ERROR_Q_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct {
    uint64_t error_sum;
    uint32_t count;
} pc_approx_mean_error_q_result;
/* Exact mean absolute raw-Q error = error_sum/count. Inputs share Q scale;
 * count is 1..65536. Failure preserves result. */
bool pc_approx_mean_error_q(const int32_t *reference, const int32_t *approximation,
                            size_t count, pc_approx_mean_error_q_result *result);
#endif

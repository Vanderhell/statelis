#include <statelis/statelis_approx_mean_error_q.h>
#include <stddef.h>

bool statelis_approx_mean_error_q(const int32_t *reference, const int32_t *approximation,
                            size_t count, statelis_approx_mean_error_q_result *result)
{
    size_t i;
    uint64_t sum = 0u;
    statelis_approx_mean_error_q_result local;
    if (reference == NULL || approximation == NULL || result == NULL ||
        count == 0u || count > 65536u) return false;
    for (i = 0u; i < count; ++i) {
        int64_t difference = (int64_t)reference[i] - (int64_t)approximation[i];
        uint64_t magnitude = difference < 0 ? (uint64_t)(-difference) : (uint64_t)difference;
        sum += magnitude;
    }
    local.error_sum = sum;
    local.count = (uint32_t)count;
    *result = local;
    return true;
}

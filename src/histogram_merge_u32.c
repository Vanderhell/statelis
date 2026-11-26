#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool statelis_histogram_merge_u32_experiment(const uint32_t *left,
                                       const uint32_t *right,
                                       size_t bin_count,
                                       uint32_t *merged_out)
{
    size_t i;
    if ((merged_out == NULL) || ((left == NULL) && (bin_count != 0u)) ||
        ((right == NULL) && (bin_count != 0u))) return false;
    for (i = 0u; i < bin_count; ++i) {
        if (left[i] > UINT32_MAX - right[i]) return false;
    }
    for (i = 0u; i < bin_count; ++i) merged_out[i] = left[i] + right[i];
    return true;
}
